#include "Cpp1.h"
#include <QFileDialog>
#include <QComboBox>
#include <QPixmap>
#include <QMessageBox>
#include <QInputDialog>
#include <QLineEdit>
#include <QPainter> 
#include <QFile>
#include <QTextStream>
#include <QFileInfo>
#include <QDir>
#include <QScrollBar>
#include <QRegularExpression>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QAbstractItemView>
#include <QProcessEnvironment>
#include <QSettings>


// 解决 VS 中文乱码
#pragma execution_character_set("utf-8")

namespace {
QString filterNoisyTrainingMessages(QString text)
{
    static const QRegularExpression flashAttentionFallback(
        QStringLiteral("FlashAttention is not available on this device\\. "
                       "Using scaled_dot_product_attention instead\\.?\\s*"));
    static const QRegularExpression onnxRuntimeAutoinstall(
        QStringLiteral("requirements: Ultralytics requirement \\['onnxruntime-gpu'\\].*\\n"
                       "(?:.*pip.*\\n)*"
                       "(?:Retry \\d/\\d failed:.*\\n)*"
                       "requirements: .*onnxruntime-gpu.*\\n?"));

    text.remove(flashAttentionFallback);
    text.remove(onnxRuntimeAutoinstall);
    return text;
}

void setupPythonUtf8Environment(QProcess* process)
{
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert("PYTHONUTF8", "1");
    env.insert("PYTHONIOENCODING", "utf-8");
    process->setProcessEnvironment(env);
}

QString decodeProcessOutput(const QByteArray& bytes)
{
    QString text = QString::fromUtf8(bytes);

    // 有些第三方工具或 pip 子进程会按 Windows 本地编码输出中文。
    // 如果 UTF-8 解码后出现替换符，就退回本地编码再解一次。
    if (text.contains(QChar(0xfffd))) {
        text = QString::fromLocal8Bit(bytes);
    }

    return text;
}

void saveAnnotationClasses(QComboBox* comboBox)
{
    QStringList classNames;
    for (int i = 0; i < comboBox->count(); ++i) {
        classNames << comboBox->itemText(i);
    }

    QSettings settings("Cpp1", "CowDetect");
    settings.setValue("annotation/classes", classNames);
}
}

Cpp1::Cpp1(QWidget* parent)//构造函数
    : QMainWindow(parent)
{
    ui.setupUi(this);//初始化窗口
    ui.textEditSplitInfo->setPlainText("请选择 data.yaml，程序会在训练时自动按 8:2 划分训练集和验证集。");

    // 读取上次保存的类别列表；第一次运行时使用 ui 里默认的 cow / others
    QSettings settings("Cpp1", "CowDetect");
    QStringList savedClasses = settings.value("annotation/classes").toStringList();
    if (!savedClasses.isEmpty()) {
        ui.comboBoxClass->clear();
        ui.comboBoxClass->addItems(savedClasses);
    }

    // ================= 1. 初始化图像标注模块 =================
    scene = new AnnotationScene(this);
    ui.graphicsView->setScene(scene);
    ui.graphicsView->setTransformationAnchor(QGraphicsView::AnchorViewCenter);
    ui.graphicsView->setResizeAnchor(QGraphicsView::AnchorViewCenter);
    ui.tableAnnotationInfo->setColumnCount(2);
    ui.tableAnnotationInfo->setHorizontalHeaderLabels(QStringList() << "图片名" << "标注数量");
    ui.tableAnnotationInfo->horizontalHeader()->setStretchLastSection(true);
    ui.tableAnnotationInfo->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    ui.tableAnnotationInfo->verticalHeader()->setVisible(false);
    ui.tableAnnotationInfo->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui.tableAnnotationInfo->setEditTriggers(QAbstractItemView::NoEditTriggers);

    scene->setCurrentClassId(ui.comboBoxClass->currentIndex());

    // 下拉框当前选项就是“新画框”的默认类别；如果选中了旧框，也会顺便改旧框类别
    connect(ui.comboBoxClass, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        scene->setSelectedAnnotationsClassId(index);
        });

    // 点选已有标注框时，让下拉框自动显示这个框当前属于 cow 还是 others
    connect(scene, &QGraphicsScene::selectionChanged, this, [this]() {
        int classId = scene->selectedAnnotationClassId();
        if (classId < 0 || classId >= ui.comboBoxClass->count()) {
            classId = 0;
        }
        bool oldBlocked = ui.comboBoxClass->blockSignals(true);
        ui.comboBoxClass->setCurrentIndex(classId);
        ui.comboBoxClass->blockSignals(oldBlocked);
        });

    // 画框、移动、缩放、删除时，只刷新当前图片这一行的标注数量
    connect(scene, &QGraphicsScene::changed, this, [this](const QList<QRectF>&) {
        updateCurrentAnnotationRow();
        });

    // 绑定第一页（图像标注）的按钮
    connect(ui.btnOpenImage, &QPushButton::clicked, this, &Cpp1::openImage);
    connect(ui.btnsave1, &QPushButton::clicked, this, &Cpp1::saveImage);

    connect(ui.btnPrev, &QPushButton::clicked, this, &Cpp1::prevImage);
    connect(ui.btnNext, &QPushButton::clicked, this, &Cpp1::nextImage);
    connect(ui.btnZoomIn, &QPushButton::clicked, this, &Cpp1::zoomInImage);
    connect(ui.btnZoomOut, &QPushButton::clicked, this, &Cpp1::zoomOutImage);
    connect(ui.btnRotateImage, &QPushButton::clicked, this, &Cpp1::rotateImageView);
    connect(ui.btnAddClass, &QPushButton::clicked, this, &Cpp1::addClass);
    connect(ui.btnDeleteClass, &QPushButton::clicked, this, &Cpp1::deleteClass);
    currentImageIndex = -1; // 顺手在构造函数里初始化一下

    // ================= 2. 初始化模型训练模块 =================
    process = new QProcess(this);

    // 绑定第二页（模型训练）的按钮
    connect(ui.btnSelectData, &QPushButton::clicked, this, &Cpp1::on_btnSelectData_clicked);
    connect(ui.btnSelectDataset, &QPushButton::clicked, this, &Cpp1::on_btnSelectDataset_clicked);
    connect(ui.btnStartTrain, &QPushButton::clicked, this, &Cpp1::on_btnStartTrain_clicked);
    connect(ui.btnStopTrain, &QPushButton::clicked, this, &Cpp1::on_btnStopTrain_clicked);

    // 绑定 QProcess 的信号槽，实现【实时日志捕获】
    connect(process, &QProcess::readyReadStandardOutput, this, &Cpp1::readProcessOutput);
    connect(process, &QProcess::readyReadStandardError, this, &Cpp1::readProcessError);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &Cpp1::processFinished);

    //connect(ui.btnSelectOnnx, &QPushButton::clicked, this, &Cpp1::on_btnSelectOnnx_clicked);
}

Cpp1::~Cpp1()
{
    // 如果关闭软件时还在训练，强行关掉后台 Python 防止内存泄漏
    if (process->state() == QProcess::Running) {
        process->kill();
        process->waitForFinished();
    }
}

// ---------------------------------------------------------
// 以下是【图像标注】相关功能 (保持原样，稳定运行)
// ---------------------------------------------------------
// 在构造函数 Cpp1::Cpp1() 里，记得加上新按钮的绑定：
// connect(ui.btnPrev, &QPushButton::clicked, this, &Cpp1::prevImage);
// connect(ui.btnNext, &QPushButton::clicked, this, &Cpp1::nextImage);
// currentImageIndex = -1; // 顺手在构造函数里初始化一下

int Cpp1::countCurrentSceneAnnotations() const//查当前画布中有几个框
{
    if (!scene) return 0;

    int count = 0;
    for (QGraphicsItem* item : scene->items()) {
        if (item->type() == QGraphicsRectItem::Type) {
            count++;
        }
    }
    return count;
}

int Cpp1::countSavedAnnotations(const QString& imagePath) const//在txt文件中查单个图片有几个框
{
    // 保存标注时固定写入 CowDataset/labels/train，这里按同样规则查对应 txt
    QFileInfo imageInfo(imagePath);
    QString labelPath = "C:/Users/admin/Desktop/CowDataset/labels/train/"
        + imageInfo.completeBaseName() + ".txt";

    QFile labelFile(labelPath);
    if (!labelFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return 0;
    }

    int count = 0;
    QTextStream in(&labelFile);
    while (!in.atEnd()) {
        if (!in.readLine().trimmed().isEmpty()) {
            count++;
        }
    }
    return count;
}

void Cpp1::updateAnnotationTable()//逐行更新右侧表格
{
    ui.tableAnnotationInfo->setRowCount(imageList.size());

    for (int row = 0; row < imageList.size(); ++row) {
        QFileInfo imageInfo(imageList[row]);
        QTableWidgetItem* nameItem = new QTableWidgetItem(imageInfo.fileName());
        QTableWidgetItem* countItem = new QTableWidgetItem(QString::number(countSavedAnnotations(imageList[row])));

        nameItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        countItem->setTextAlignment(Qt::AlignCenter);

        ui.tableAnnotationInfo->setItem(row, 0, nameItem);
        ui.tableAnnotationInfo->setItem(row, 1, countItem);
    }

    updateCurrentAnnotationRow();
}

void Cpp1::updateCurrentAnnotationRow()//更新右侧表格和当前画布同步
{
    if (currentImageIndex < 0 || currentImageIndex >= imageList.size()) {
        return;
    }

    int count = countCurrentSceneAnnotations();
    if (count == 0) {
        count = countSavedAnnotations(imageList[currentImageIndex]);
    }

    QTableWidgetItem* countItem = ui.tableAnnotationInfo->item(currentImageIndex, 1);
    if (!countItem) {
        countItem = new QTableWidgetItem();
        ui.tableAnnotationInfo->setItem(currentImageIndex, 1, countItem);
    }
    countItem->setText(QString::number(count));
    countItem->setTextAlignment(Qt::AlignCenter);

    ui.tableAnnotationInfo->selectRow(currentImageIndex);
}


void Cpp1::openImage()
{
    QString fileName = QFileDialog::getOpenFileName(this, "打开图片", "C:/Users/admin/Desktop", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (fileName.isEmpty()) return;

    // 1. 找到这张图片所在的文件夹
    QFileInfo fileInfo(fileName);
    QDir dir = fileInfo.absoluteDir();

    // 2. 把这个文件夹里所有的图片都找出来
    QStringList filters;
    filters << "*.png" << "*.jpg" << "*.jpeg" << "*.bmp";
    dir.setNameFilters(filters);
    dir.setSorting(QDir::Name); // 按名字按拼音/字母排序，保证顺序不会乱

    QFileInfoList fileList = dir.entryInfoList();
    imageList.clear();
    for (const QFileInfo& info : fileList) {//遍历 fileList 中的每一个元素
        imageList.append(info.absoluteFilePath());
    }

    // 3. 定位当前是第几张
    currentImageIndex = imageList.indexOf(fileName);

    // 4. 刷新右侧表格，显示本文件夹所有图片和已保存的标注数量
    updateAnnotationTable();

    // 4. 加载这张图
    loadImageAtIndex(currentImageIndex);
}

// 这是专门用来在画板上显示图片的内部函数
void Cpp1::loadImageAtIndex(int index)
{
    if (index < 0 || index >= imageList.size()) return;

    currentImagePath = imageList[index];
    QPixmap pixmap(currentImagePath);
    scene->clear();
    scene->addPixmap(pixmap);
    scene->setSceneRect(pixmap.rect());
    ui.graphicsView->resetTransform();
    ui.graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    updateCurrentAnnotationRow();

    
    
    this->setWindowTitle(QString("图像标注 - %1").arg(QFileInfo(currentImagePath).fileName()));

    
}

void Cpp1::prevImage()
{
    if (currentImageIndex > 0) {
        currentImageIndex--;
        loadImageAtIndex(currentImageIndex);
    }
    else {
        QMessageBox::information(this, "提示", "已经是第一张啦！");
    }
}

void Cpp1::nextImage()
{
    if (currentImageIndex < imageList.size() - 1) {
        // 如果你想做到全自动，可以在这里加一句 saveImage();
        // 这样只要你点下一张，上一张的框和图就会自动保存进弹药库，完全不用点保存！
        // 如果想自己掌控，就保留手动点保存。

        currentImageIndex++;
        loadImageAtIndex(currentImageIndex);
    }
    else {
        QMessageBox::information(this, "提示", "已经是最后一张啦！");
    }
}

void Cpp1::zoomInImage()
{
    // 只放大显示视图，不改变原图和标注坐标
    ui.graphicsView->scale(1.25, 1.25);
}

void Cpp1::zoomOutImage()
{
    // 只缩小显示视图，不改变原图和标注坐标
    ui.graphicsView->scale(0.8, 0.8);
}

void Cpp1::rotateImageView()
{
    // 顺时针旋转视图 90 度；保存时仍按原图坐标写入 YOLO 标签
    ui.graphicsView->rotate(90);
}

void Cpp1::addClass()
{
    bool ok = false;
    QString className = QInputDialog::getText(
        this,
        "新增类别",
        "请输入新的类别名称：",
        QLineEdit::Normal,
        "",
        &ok
    ).trimmed();

    if (!ok || className.isEmpty()) {
        return;
    }

    // 防止重复添加同名类别，避免训练时 names 顺序混乱
    for (int i = 0; i < ui.comboBoxClass->count(); ++i) {
        if (ui.comboBoxClass->itemText(i).compare(className, Qt::CaseInsensitive) == 0) {
            QMessageBox::information(this, "提示", "这个类别已经存在。");
            return;
        }
    }

    ui.comboBoxClass->addItem(className);
    ui.comboBoxClass->setCurrentIndex(ui.comboBoxClass->count() - 1);
    saveAnnotationClasses(ui.comboBoxClass);
    QMessageBox::information(this, "提示", "类别已新增。记得同步修改 data.yaml 里的 nc 和 names。");
}

void Cpp1::deleteClass()
{
    int index = ui.comboBoxClass->currentIndex();
    if (index < 0) {
        return;
    }

    if (ui.comboBoxClass->count() <= 1) {
        QMessageBox::warning(this, "提示", "至少要保留一个类别，不能全部删除。");
        return;
    }

    QString className = ui.comboBoxClass->currentText();
    int result = QMessageBox::question(
        this,
        "删除类别",
        QString("确定删除类别“%1”吗？\n当前画布中属于这个类别的标注框会改为第一个类别。").arg(className),
        QMessageBox::Yes | QMessageBox::No
    );

    if (result != QMessageBox::Yes) {
        return;
    }

    bool oldBlocked = ui.comboBoxClass->blockSignals(true);
    ui.comboBoxClass->removeItem(index);
    scene->removeClassId(index);

    int nextIndex = qMin(index, ui.comboBoxClass->count() - 1);
    ui.comboBoxClass->setCurrentIndex(nextIndex);
    ui.comboBoxClass->blockSignals(oldBlocked);
    scene->setCurrentClassId(nextIndex);
    saveAnnotationClasses(ui.comboBoxClass);
    updateCurrentAnnotationRow();

    QMessageBox::information(this, "提示", "类别已删除。记得同步修改 data.yaml 里的 nc 和 names。");
}

void Cpp1::saveImage()
{
    if (!scene || scene->items().isEmpty()) {
        QMessageBox::warning(this, "提示", "当前画布为空，没有可保存的标注框！");
        return;
    }
    if (currentImagePath.isEmpty()) {
        QMessageBox::warning(this, "错误", "找不到原始图片路径！");
        return;
    }

    // 1.
    // 如果以后把文件夹移动了，记得来这里改路径
    QString datasetRoot = "C:/Users/admin/Desktop/CowDataset";

    QString imgDir = datasetRoot + "/images/train";
    QString lblDir = datasetRoot + "/labels/train";

    // 自动检查文件夹是否存在，如果不存在就自动建好
    QDir dir;
    dir.mkpath(imgDir);
    dir.mkpath(lblDir);

    // 获取当前图片的名字 (比如 "niu_01") 和后缀 (比如 "jpg")
    QFileInfo fileInfo(currentImagePath);
    QString baseName = fileInfo.completeBaseName();
    QString suffix = fileInfo.suffix();

    // 2. 自动化：把【干净的原图】复制到 images/train 里
    QString newImgPath = imgDir + "/" + baseName + "." + suffix;
    if (QFile::exists(newImgPath)) {
        QFile::remove(newImgPath); // 如果之前存过同名的，先删掉旧的
    }
    QFile::copy(currentImagePath, newImgPath);

    // 3. 自动化：把【计算好的 txt 坐标】直接写到 labels/train 里
    QString txtPath = lblDir + "/" + baseName + ".txt";
    QFile txtFile(txtPath);
    if (txtFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&txtFile);
        qreal imgWidth = scene->sceneRect().width();
        qreal imgHeight = scene->sceneRect().height();

        for (QGraphicsItem* item : scene->items()) {
            if (item->type() == QGraphicsRectItem::Type) {
                QGraphicsRectItem* rectItem = qgraphicsitem_cast<QGraphicsRectItem*>(item);
                AnnotationRectItem* annotationItem = dynamic_cast<AnnotationRectItem*>(rectItem);
                int classId = annotationItem ? annotationItem->classId() : 0;
                QRectF rect = rectItem->sceneBoundingRect().intersected(scene->sceneRect());
                qreal x_center = (rect.x() + rect.width() / 2.0) / imgWidth;
                qreal y_center = (rect.y() + rect.height() / 2.0) / imgHeight;
                qreal width_norm = rect.width() / imgWidth;
                qreal height_norm = rect.height() / imgHeight;

                out << classId << " " << QString::number(x_center, 'f', 6) << " " << QString::number(y_center, 'f', 6) << " "
                    << QString::number(width_norm, 'f', 6) << " " << QString::number(height_norm, 'f', 6) << "\n";
            }
        }
        txtFile.close();
    }

    // 弹出成功提示
    QMessageBox::information(this, "打标归档成功", "原始图片和 TXT 标签已自动送入 CowDataset文件夹");
    updateAnnotationTable();
}

// ---------------------------------------------------------
// 以下是【模型训练】相关功能 
// ---------------------------------------------------------

void Cpp1::updateDatasetSplitInfo(const QString& yamlPath)//点击选择yaml按钮后
{
    QFile yamlFile(yamlPath);
    if (!yamlFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        ui.textEditSplitInfo->setPlainText("无法读取 data.yaml，请重新选择配置文件。");
        return;
    }

    QString trainPath;
    QString valPath;
    QTextStream in(&yamlFile);

    // 简单读取 yaml 里的 train / val 路径；当前项目的配置格式比较固定，这样更轻量
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.startsWith("#") || !line.contains(":")) {
            continue;
        }

        int colonIndex = line.indexOf(":");
        QString key = line.left(colonIndex).trimmed();
        QString value = line.mid(colonIndex + 1).trimmed();
        int commentIndex = value.indexOf("#");
        if (commentIndex >= 0) {
            value = value.left(commentIndex).trimmed();
        }
        value.remove("\"");
        value.remove("'");

        if (key == "train") {
            trainPath = value;
        }
        else if (key == "val") {
            valPath = value;
        }
    }

    if (trainPath.isEmpty()) {
        ui.textEditSplitInfo->setPlainText("data.yaml 中没有找到 train 路径，请检查配置。");
        return;
    }

    QFileInfo yamlInfo(yamlPath);
    QDir yamlDir = yamlInfo.absoluteDir();
    QFileInfo trainInfo(trainPath);
    QString trainAbsPath = trainInfo.isAbsolute() ? trainInfo.absoluteFilePath() : yamlDir.absoluteFilePath(trainPath);
    QFileInfo valInfo(valPath);
    QString valAbsPath = valPath.isEmpty()
        ? trainAbsPath
        : (valInfo.isAbsolute() ? valInfo.absoluteFilePath() : yamlDir.absoluteFilePath(valPath));

    QDir trainDir(trainAbsPath);
    QStringList filters;
    filters << "*.jpg" << "*.jpeg" << "*.png" << "*.bmp" << "*.tif" << "*.tiff" << "*.webp";
    QFileInfoList imageFiles = trainDir.entryInfoList(filters, QDir::Files, QDir::Name);
    int totalImages = imageFiles.size();

    int trainCount = totalImages;
    int valCount = 0;
    if (totalImages >= 2) {
        valCount = qMax(1, qRound(totalImages * 0.2));
        valCount = qMin(valCount, totalImages - 1);
        trainCount = totalImages - valCount;
    }
    else if (totalImages == 1) {
        valCount = 1;
        trainCount = 1;
    }

    QString autosplitDir = QDir::current().absoluteFilePath("runs/autosplit");
    QString tempYaml = QDir(autosplitDir).absoluteFilePath("data.yaml");

    bool autoSplit = valAbsPath == trainAbsPath || valPath.isEmpty();
    QString info;
    if (autoSplit) {
        info = QString(
            "已选择 data.yaml，训练时会自动按 8:2 划分。\n"
            "图片总数：%1 张，训练：%2 张，验证：%3 张。\n"
            "临时路径：%4")
            .arg(totalImages)
            .arg(trainCount)
            .arg(valCount)
            .arg(tempYaml);
    }
    else {
        info = QString(
            "已选择 data.yaml，并检测到独立验证集。\n"
            "训练路径：%1\n"
            "验证路径：%2")
            .arg(trainAbsPath)
            .arg(valAbsPath);
    }

    ui.textEditSplitInfo->setPlainText(info);
}

void Cpp1::on_btnSelectData_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, "选择 data.yaml 配置文件", "", "YAML (*.yaml *.yml)");
    if (!fileName.isEmpty()) {
        ui.lineEditDataPath->setText(fileName);
        updateDatasetSplitInfo(fileName);
    }
}

void Cpp1::on_btnSelectDataset_clicked()
{
    QString datasetDir = QFileDialog::getExistingDirectory(
        this,
        "选择数据集文件夹",
        "C:/Users/admin/Desktop/CowDataset"
    );
    if (datasetDir.isEmpty()) {
        return;
    }

    QDir datasetRoot(datasetDir);

    // 如果用户误选到了 images/train，就自动回到 CowDataset 根目录
    if (datasetRoot.dirName() == "train") {
        datasetRoot.cdUp();
        if (datasetRoot.dirName() == "images") {
            datasetRoot.cdUp();
        }
    }

    QString trainImageDir = datasetRoot.absoluteFilePath("images/train");
    QString trainLabelDir = datasetRoot.absoluteFilePath("labels/train");

    if (!QDir(trainImageDir).exists()) {
        QMessageBox::warning(this, "数据集不完整", "没有找到 images/train 文件夹，请选择 CowDataset 根目录。");
        return;
    }
    if (!QDir(trainLabelDir).exists()) {
        QMessageBox::warning(this, "数据集不完整", "没有找到 labels/train 文件夹，请先完成标注保存。");
        return;
    }

    QString yamlPath = datasetRoot.absoluteFilePath("auto_data.yaml");
    QFile yamlFile(yamlPath);
    if (!yamlFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "写入失败", "无法在数据集文件夹中生成 auto_data.yaml。");
        return;
    }

    QTextStream out(&yamlFile);
    out << "# 自动生成的数据集配置文件\n";
    out << "# train 和 val 暂时都指向 images/train，训练脚本会自动按 8:2 划分\n";
    out << "train: " << QDir::fromNativeSeparators(trainImageDir) << "\n";
    out << "val: " << QDir::fromNativeSeparators(trainImageDir) << "\n";
    out << "nc: " << ui.comboBoxClass->count() << "\n";
    out << "names: [";
    for (int i = 0; i < ui.comboBoxClass->count(); ++i) {
        QString className = ui.comboBoxClass->itemText(i);
        className.replace("'", "\\'");
        if (i > 0) {
            out << ", ";
        }
        out << "'" << className << "'";
    }
    out << "]\n";
    yamlFile.close();

    ui.lineEditDataPath->setText(yamlPath);
    updateDatasetSplitInfo(yamlPath);
    QMessageBox::information(
        this,
        "数据集已选择",
        QString("已生成训练配置：\n%1").arg(QDir::toNativeSeparators(yamlPath))
    );
}

void Cpp1::on_btnStartTrain_clicked()
{
    QString dataPath = ui.lineEditDataPath->text();
    if (dataPath.isEmpty()) {
        QMessageBox::warning(this, "警告", "请先选择 data.yaml 配置文件！");
        return;
    }

    // 从界面获取参数
    QString epochs = QString::number(ui.spinBoxEpochs->value());
    QString batch = QString::number(ui.spinBoxBatch->value());
    QString imgsz = QString::number(ui.spinBoxImgsz->value());

    // 准备执行命令
    QStringList arguments;

    // -u 参数让 Python 实时输出日志，不要缓存
    arguments << "-u" << "train_wrapper.py";
    arguments << "--data" << dataPath;
    arguments << "--epochs" << epochs;
    arguments << "--batch" << batch;
    arguments << "--imgsz" << imgsz;

    ui.textEditLogs->clear();
    ui.textEditLogs->append("<b>>>> 正在启动 YOLO 训练引擎...</b><br>");
    lastLossCurvePath.clear();
    ui.labelLossCurve->clear();
    ui.labelLossCurve->setText("训练结束后显示 loss 曲线");

    // 禁用开始按钮，防止重复点击
    ui.btnStartTrain->setEnabled(false);

    
    setupPythonUtf8Environment(process);
    process->start("F:/Anaconda/envs/tuiduipytorch/python.exe", arguments);
}

void Cpp1::on_btnStopTrain_clicked()
{
    if (process->state() != QProcess::Running) {
        ui.textEditLogs->append("<font color='orange'><b>当前没有正在运行的训练任务。</b></font>");
        return;
    }

    QStringList args = process->arguments();
    if (!args.contains("train_wrapper.py")) {
        ui.textEditLogs->append("<font color='orange'><b>当前运行的不是训练任务，停止训练按钮不会处理它。</b></font>");
        return;
    }

    ui.textEditLogs->append("<font color='orange'><b>正在停止训练，请稍候...</b></font>");
    ui.btnStartTrain->setEnabled(true);

    // 先温和请求退出；如果 Python 没响应，再强制结束进程
    process->terminate();
    if (!process->waitForFinished(3000)) {
        process->kill();
        process->waitForFinished();
    }
}

void Cpp1::readProcessOutput()
{
    QByteArray output = process->readAllStandardOutput();

    // 1. 优先 UTF-8，遇到 pip/第三方工具的本地编码输出时自动兜底
    QString text = decodeProcessOutput(output);

    // 2. 过滤掉那些绿色的转义字符
    static QRegularExpression ansiRegex("\u001b\\[[0-9;]*[a-zA-Z]");
    text.remove(ansiRegex);
    text = filterNoisyTrainingMessages(text);
    if (text.isEmpty()) {
        return;
    }

    // 3. 
    // 获取当前 process 正在执行的命令参数
    QStringList args = process->arguments();

    if (args.contains("export_wrapper.py")) {
        ui.textEditQuantLog->insertPlainText(text);
    }
    else if (args.contains("predict_wrapper.py")) { // 【新增这三行】推理日志去推理框
        ui.textEditInferenceLog->insertPlainText(text);
    }
    else {
        static QRegularExpression lossCurveRegex(QStringLiteral("LOSS_CURVE_PATH:\\s*(.+)"));
        QRegularExpressionMatch match = lossCurveRegex.match(text);
        if (match.hasMatch()) {
            lastLossCurvePath = match.captured(1).trimmed();
            text.remove(lossCurveRegex);
        }

        ui.textEditLogs->insertPlainText(text);
    }
}

void Cpp1::showLossCurve(const QString& imagePath)
{
    if (imagePath.isEmpty() || !QFile::exists(imagePath)) {
        ui.labelLossCurve->setText("未找到 loss 曲线图片");
        ui.labelLossCurve->setPixmap(QPixmap());
        return;
    }

    QPixmap pixmap(imagePath);
    if (pixmap.isNull()) {
        ui.labelLossCurve->setText("loss 曲线加载失败");
        return;
    }

    ui.labelLossCurve->setPixmap(
        pixmap.scaled(
            ui.labelLossCurve->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}

void Cpp1::readProcessError()
{
    QByteArray errorOut = process->readAllStandardError();
    QString text = decodeProcessOutput(errorOut);
    text = filterNoisyTrainingMessages(text);
    if (text.isEmpty()) {
        return;
    }

    // 准备要插入的带换行的 HTML
    QString htmlText = "<font color='white'>" + text.replace("\n", "<br>") + "</font>";

    // 获取当前是谁在跑
    QStringList args = process->arguments();

    // 智能分流
    if (args.contains("export_wrapper.py")) {
        ui.textEditQuantLog->moveCursor(QTextCursor::End);
        ui.textEditQuantLog->insertHtml(htmlText);
        ui.textEditQuantLog->moveCursor(QTextCursor::End);
    }
    else {
        ui.textEditLogs->moveCursor(QTextCursor::End);
        ui.textEditLogs->insertHtml(htmlText);
        ui.textEditLogs->moveCursor(QTextCursor::End);
    }
}

void Cpp1::processFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    // 获取当前是谁在跑，用来做逻辑判断
    QStringList args = process->arguments();

    // 1. 定义三个路标（判断当前结束的是哪个任务）
    bool isTrain = args.contains("train_wrapper.py");
    bool isQuant = args.contains("export_wrapper.py");
    bool isPredict = args.contains("predict_wrapper.py");

    // 2. 恢复对应的按钮状态
    if (isTrain) {
        ui.btnStartTrain->setEnabled(true);
    }
    if (isPredict) {
        ui.btnStartInference->setEnabled(true);
    }
    // 注意：量化通常复用按钮或者状态，也可以在这里恢复量化按钮

    // 3. 动态生成任务名称
    QString taskName = "任务";
    if (isTrain) taskName = "训练";
    else if (isQuant) taskName = "量化";
    else if (isPredict) taskName = "批量推理";

    // 4. 准备提示消息
    QString msg;
    if (exitStatus == QProcess::NormalExit && exitCode == 0) {
        msg = QString("<br><font color='blue'><b> %1完成！</b></font>").arg(taskName);
        if (isTrain) {
            showLossCurve(lastLossCurvePath);
        }
    }
    else {
        msg = QString("<br><font color='red'><b> %1异常退出 (退出码: %2)</b></font>").arg(taskName).arg(exitCode);
    }

    // 5. 【核心路由】三路智能分派
    if (isQuant) {
        ui.textEditQuantLog->append(msg);
    }
    else if (isPredict) {
        ui.textEditInferenceLog->append(msg);
    }
    else {
        // 默认为训练日志框
        ui.textEditLogs->append(msg);
    }
}

// 1. 选择最佳权重文件 (best.pt)
void Cpp1::on_btnSelectWeights_clicked()
{
    // 弹出一个文件选择对话框，只允许选 .pt 文件
    QString fileName = QFileDialog::getOpenFileName(this,
        QString::fromLocal8Bit("选择 YOLO 权重文件"),
        "",
        "PyTorch Models (*.pt)");

    if (!fileName.isEmpty()) {
        ui.lineEditWeightsPath->setText(fileName);
    }
}

// 2. 启动量化导出进程

void Cpp1::on_btnStartQuant_clicked()

{

    QString ptPath = ui.lineEditWeightsPath->text();

    if

        (ptPath.isEmpty()) {

        ui.textEditQuantLog->append(QString::fromLocal8Bit(

            "错误：请先选择权重文件！"

        ));

        return

            ;

    }



    // 获取下拉框选中的格式

    QString formatText = ui.comboQuantFormat->currentText();

    QString formatArg =

        "onnx"; // 默认使用 onnx

    if (formatText.contains("TensorRT"

    )) {

        formatArg =

            "engine"

            ;

    }



    // 准备发送给 Python 的命令参数

    QStringList arguments;

    arguments <<

        "export_wrapper.py"

        <<

        "--weights"

        << ptPath

        <<

        "--format"

        << formatArg;







    // 清空一下日志框，准备迎接新数据

    ui.textEditQuantLog->clear();

    ui.textEditQuantLog->append("<b>正在启动模型量化程序...</b>");









    setupPythonUtf8Environment(process);
    process->start("F:/Anaconda/envs/tuiduipytorch/python.exe", arguments);

}

// 1. 选择验证集(val)文件夹
void Cpp1::on_btnSelectValDir_clicked()
{
    // 弹出文件夹选择框，为了方便，默认打开路径设为你桌面的数据集目录
    QString dirPath = QFileDialog::getExistingDirectory(this,
        QString::fromLocal8Bit("选择 val 验证集文件夹"),
        "C:/Users/admin/Desktop/CowDataset/images");

    if (!dirPath.isEmpty()) {
        ui.lineEditValDir->setText(dirPath);
    }
}

void Cpp1::on_btnStartInference_clicked()
{
    QString valDirPath = ui.lineEditValDir->text();

    // 【新增】：获取界面上选择的 ONNX 路径
    QString onnxAbsPath = ui.lineEditOnnxPath->text();

    if (valDirPath.isEmpty()) {
        ui.textEditInferenceLog->append("<b><font color='red'>错误：请先选择验证集文件夹！</font></b>");
        return;
    }

    ui.textEditInferenceLog->clear();
    ui.textEditInferenceLog->append("<b><font color='blue'>启动 Python 批量推理后台...</font></b>");

    // 准备发送给 Python 的命令参数
    QStringList arguments;
    arguments << "-u" << "predict_wrapper.py"
        << "--weights" << onnxAbsPath
        << "--source" << valDirPath;

    // 防止手抖重复点击
    ui.btnStartInference->setEnabled(false);

    // 合并报错通道并执行你绝对路径下的 Python
    process->setProcessChannelMode(QProcess::MergedChannels);
    setupPythonUtf8Environment(process);
    process->start("F:/Anaconda/envs/tuiduipytorch/python.exe", arguments);
}

void Cpp1::on_btnSelectOnnx_clicked()
{
    // 兼容 .onnx、.engine 和 .xml 三种格式，并增加下拉分类
    QString filePath = QFileDialog::getOpenFileName(this,
        QString::fromLocal8Bit("选择 YOLO 权重文件"),
        "F:/QTsrc/Cpp1/Cpp1", // 默认打开路径
        "支持的模型 (*.onnx *.engine *.xml);;ONNX 模型 (*.onnx);;TensorRT 模型 (*.engine);;OpenVINO 模型 (*.xml)");

    if (!filePath.isEmpty()) {
        ui.lineEditOnnxPath->setText(filePath);
    }
}


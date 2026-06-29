/********************************************************************************
** Form generated from reading UI file 'Cpp1.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CPP1_H
#define UI_CPP1_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_Cpp1Class
{
public:
    QWidget *centralWidget;
    QTabWidget *btnPrev_2;
    QWidget *tab;
    QGraphicsView *graphicsView;
    QPushButton *btnOpenImage;
    QPushButton *btnsave1;
    QPushButton *btnPrev;
    QPushButton *btnNext;
    QLabel *labelClass;
    QComboBox *comboBoxClass;
    QPushButton *btnZoomIn;
    QPushButton *btnZoomOut;
    QPushButton *btnRotateImage;
    QTableWidget *tableAnnotationInfo;
    QPushButton *btnAddClass;
    QPushButton *btnDeleteClass;
    QWidget *tab_2;
    QLineEdit *lineEditDataPath;
    QSpinBox *spinBoxEpochs;
    QSpinBox *spinBoxBatch;
    QPushButton *btnStartTrain;
    QPushButton *btnStopTrain;
    QTextEdit *textEditLogs;
    QLabel *labelLossCurveTitle;
    QLabel *labelLossCurve;
    QTextEdit *textEditSplitInfo;
    QPushButton *btnSelectData;
    QPushButton *btnSelectDataset;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_8;
    QSpinBox *spinBoxImgsz;
    QWidget *tab_3;
    QGroupBox *groupBox;
    QPushButton *btnStartQuant;
    QComboBox *comboQuantFormat;
    QTextEdit *textEditQuantLog;
    QLineEdit *lineEditWeightsPath;
    QLabel *label_7;
    QPushButton *btnSelectWeights;
    QLabel *label_6;
    QGroupBox *groupBox_2;
    QLabel *labelValDir;
    QLabel *labelModelPath;
    QTextEdit *textEditInferenceLog;
    QPushButton *btnStartInference;
    QLineEdit *lineEditOnnxPath;
    QPushButton *btnSelectValDir;
    QLineEdit *lineEditValDir;
    QPushButton *btnSelectOnnx;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *Cpp1Class)
    {
        if (Cpp1Class->objectName().isEmpty())
            Cpp1Class->setObjectName("Cpp1Class");
        Cpp1Class->resize(894, 572);
        centralWidget = new QWidget(Cpp1Class);
        centralWidget->setObjectName("centralWidget");
        btnPrev_2 = new QTabWidget(centralWidget);
        btnPrev_2->setObjectName("btnPrev_2");
        btnPrev_2->setGeometry(QRect(20, 30, 851, 481));
        tab = new QWidget();
        tab->setObjectName("tab");
        graphicsView = new QGraphicsView(tab);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(130, 20, 360, 260));
        btnOpenImage = new QPushButton(tab);
        btnOpenImage->setObjectName("btnOpenImage");
        btnOpenImage->setGeometry(QRect(130, 340, 90, 28));
        btnsave1 = new QPushButton(tab);
        btnsave1->setObjectName("btnsave1");
        btnsave1->setGeometry(QRect(230, 340, 90, 28));
        btnPrev = new QPushButton(tab);
        btnPrev->setObjectName("btnPrev");
        btnPrev->setGeometry(QRect(130, 300, 90, 28));
        btnNext = new QPushButton(tab);
        btnNext->setObjectName("btnNext");
        btnNext->setGeometry(QRect(230, 300, 90, 28));
        labelClass = new QLabel(tab);
        labelClass->setObjectName("labelClass");
        labelClass->setGeometry(QRect(340, 304, 41, 21));
        comboBoxClass = new QComboBox(tab);
        comboBoxClass->addItem(QString());
        comboBoxClass->addItem(QString());
        comboBoxClass->setObjectName("comboBoxClass");
        comboBoxClass->setGeometry(QRect(385, 300, 115, 28));
        btnZoomIn = new QPushButton(tab);
        btnZoomIn->setObjectName("btnZoomIn");
        btnZoomIn->setGeometry(QRect(25, 70, 80, 28));
        btnZoomOut = new QPushButton(tab);
        btnZoomOut->setObjectName("btnZoomOut");
        btnZoomOut->setGeometry(QRect(25, 110, 80, 28));
        btnRotateImage = new QPushButton(tab);
        btnRotateImage->setObjectName("btnRotateImage");
        btnRotateImage->setGeometry(QRect(25, 150, 80, 28));
        tableAnnotationInfo = new QTableWidget(tab);
        if (tableAnnotationInfo->columnCount() < 2)
            tableAnnotationInfo->setColumnCount(2);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableAnnotationInfo->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableAnnotationInfo->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        tableAnnotationInfo->setObjectName("tableAnnotationInfo");
        tableAnnotationInfo->setGeometry(QRect(520, 20, 315, 400));
        tableAnnotationInfo->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tableAnnotationInfo->setSelectionBehavior(QAbstractItemView::SelectItems);
        tableAnnotationInfo->setColumnCount(2);
        btnAddClass = new QPushButton(tab);
        btnAddClass->setObjectName("btnAddClass");
        btnAddClass->setGeometry(QRect(340, 340, 75, 28));
        btnDeleteClass = new QPushButton(tab);
        btnDeleteClass->setObjectName("btnDeleteClass");
        btnDeleteClass->setGeometry(QRect(425, 340, 75, 28));
        btnPrev_2->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        lineEditDataPath = new QLineEdit(tab_2);
        lineEditDataPath->setObjectName("lineEditDataPath");
        lineEditDataPath->setGeometry(QRect(95, 20, 245, 28));
        spinBoxEpochs = new QSpinBox(tab_2);
        spinBoxEpochs->setObjectName("spinBoxEpochs");
        spinBoxEpochs->setGeometry(QRect(95, 130, 58, 26));
        spinBoxEpochs->setMinimum(10);
        spinBoxBatch = new QSpinBox(tab_2);
        spinBoxBatch->setObjectName("spinBoxBatch");
        spinBoxBatch->setGeometry(QRect(95, 160, 58, 26));
        spinBoxBatch->setMinimum(4);
        btnStartTrain = new QPushButton(tab_2);
        btnStartTrain->setObjectName("btnStartTrain");
        btnStartTrain->setGeometry(QRect(35, 260, 120, 32));
        btnStopTrain = new QPushButton(tab_2);
        btnStopTrain->setObjectName("btnStopTrain");
        btnStopTrain->setGeometry(QRect(35, 305, 120, 32));
        textEditLogs = new QTextEdit(tab_2);
        textEditLogs->setObjectName("textEditLogs");
        textEditLogs->setGeometry(QRect(220, 150, 340, 281));
        QFont font;
        font.setFamilies({QString::fromUtf8("Consolas")});
        textEditLogs->setFont(font);
        textEditLogs->setStyleSheet(QString::fromUtf8("background-color: #001f3f; \n"
"color: #FFFFFF;\n"
"font-family: 'Consolas'; /* \345\273\272\350\256\256\346\215\242\346\210\220\350\277\231\344\270\252\347\250\213\345\272\217\345\221\230\344\270\223\347\224\250\345\255\227\344\275\223 */"));
        textEditLogs->setLineWrapMode(QTextEdit::NoWrap);
        labelLossCurveTitle = new QLabel(tab_2);
        labelLossCurveTitle->setObjectName("labelLossCurveTitle");
        labelLossCurveTitle->setGeometry(QRect(580, 120, 121, 19));
        labelLossCurve = new QLabel(tab_2);
        labelLossCurve->setObjectName("labelLossCurve");
        labelLossCurve->setGeometry(QRect(580, 150, 251, 281));
        labelLossCurve->setStyleSheet(QString::fromUtf8("background-color: #ffffff;\n"
"border: 1px solid #c8d6e5;\n"
"color: #666666;"));
        labelLossCurve->setFrameShape(QFrame::Box);
        labelLossCurve->setAlignment(Qt::AlignCenter);
        labelLossCurve->setScaledContents(false);
        textEditSplitInfo = new QTextEdit(tab_2);
        textEditSplitInfo->setObjectName("textEditSplitInfo");
        textEditSplitInfo->setGeometry(QRect(360, 20, 471, 95));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Microsoft YaHei UI")});
        font1.setPointSize(9);
        textEditSplitInfo->setFont(font1);
        textEditSplitInfo->setStyleSheet(QString::fromUtf8("background-color: #f8fbff;\n"
"border: 1px solid #c8d6e5;\n"
"color: #1f2933;"));
        textEditSplitInfo->setReadOnly(true);
        btnSelectData = new QPushButton(tab_2);
        btnSelectData->setObjectName("btnSelectData");
        btnSelectData->setGeometry(QRect(95, 60, 120, 30));
        btnSelectDataset = new QPushButton(tab_2);
        btnSelectDataset->setObjectName("btnSelectDataset");
        btnSelectDataset->setGeometry(QRect(220, 60, 120, 30));
        label = new QLabel(tab_2);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 24, 81, 19));
        label_2 = new QLabel(tab_2);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(10, 130, 81, 19));
        label_3 = new QLabel(tab_2);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 160, 81, 19));
        label_4 = new QLabel(tab_2);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 65, 81, 19));
        label_5 = new QLabel(tab_2);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(220, 120, 69, 19));
        label_8 = new QLabel(tab_2);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(10, 190, 81, 19));
        spinBoxImgsz = new QSpinBox(tab_2);
        spinBoxImgsz->setObjectName("spinBoxImgsz");
        spinBoxImgsz->setGeometry(QRect(95, 190, 58, 26));
        spinBoxImgsz->setMinimum(32);
        spinBoxImgsz->setMaximum(2048);
        spinBoxImgsz->setSingleStep(32);
        spinBoxImgsz->setValue(640);
        btnPrev_2->addTab(tab_2, QString());
        tab_3 = new QWidget();
        tab_3->setObjectName("tab_3");
        groupBox = new QGroupBox(tab_3);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(40, 30, 781, 191));
        groupBox->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    background-color: #f5f6f7; /* \346\236\201\346\265\205\347\232\204\351\253\230\347\272\247\347\201\260\350\203\214\346\231\257 */\n"
"    border: 1px solid #dcdfe6; /* \346\267\241\346\267\241\347\232\204\347\201\260\350\211\262\350\276\271\346\241\206 */\n"
"    border-radius: 6px;        /* \347\250\215\345\276\256\345\234\206\346\266\246\347\232\204\350\276\271\350\247\222 */\n"
"    margin-top: 15px;          /* \347\273\231\351\241\266\351\203\250\347\232\204\346\240\207\351\242\230\347\225\231\345\207\272\347\251\272\351\227\264 */\n"
"    font-weight: bold;         /* \346\240\207\351\242\230\345\212\240\347\262\227 */\n"
"    color: #303133;            /* \346\240\207\351\242\230\346\226\207\345\255\227\351\242\234\350\211\262 */\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top left;\n"
"    padding: 0 5px;\n"
"    left: 10px;               /* \346\240\207\351\242\230\347\250\215\345\276\256\345\276\200\345\217\263\351\235\240\344"
                        "\270\200\347\202\271\357\274\214\344\270\215\351\202\243\344\271\210\346\213\245\346\214\244 */\n"
"}"));
        btnStartQuant = new QPushButton(groupBox);
        btnStartQuant->setObjectName("btnStartQuant");
        btnStartQuant->setGeometry(QRect(115, 135, 150, 34));
        QFont font2;
        font2.setPointSize(10);
        font2.setBold(true);
        btnStartQuant->setFont(font2);
        comboQuantFormat = new QComboBox(groupBox);
        comboQuantFormat->addItem(QString());
        comboQuantFormat->addItem(QString());
        comboQuantFormat->setObjectName("comboQuantFormat");
        comboQuantFormat->setGeometry(QRect(105, 92, 190, 28));
        textEditQuantLog = new QTextEdit(groupBox);
        textEditQuantLog->setObjectName("textEditQuantLog");
        textEditQuantLog->setGeometry(QRect(330, 30, 420, 140));
        textEditQuantLog->setStyleSheet(QString::fromUtf8("QTextEdit {\n"
"    background-color: white;\n"
"    color: #222222;\n"
"}"));
        textEditQuantLog->setReadOnly(true);
        lineEditWeightsPath = new QLineEdit(groupBox);
        lineEditWeightsPath->setObjectName("lineEditWeightsPath");
        lineEditWeightsPath->setGeometry(QRect(105, 30, 190, 28));
        label_7 = new QLabel(groupBox);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(10, 96, 91, 19));
        btnSelectWeights = new QPushButton(groupBox);
        btnSelectWeights->setObjectName("btnSelectWeights");
        btnSelectWeights->setGeometry(QRect(105, 60, 120, 28));
        label_6 = new QLabel(groupBox);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(10, 30, 101, 19));
        groupBox_2 = new QGroupBox(tab_3);
        groupBox_2->setObjectName("groupBox_2");
        groupBox_2->setGeometry(QRect(40, 230, 781, 191));
        groupBox_2->setStyleSheet(QString::fromUtf8("QGroupBox {\n"
"    background-color: #f5f6f7; /* \346\236\201\346\265\205\347\232\204\351\253\230\347\272\247\347\201\260\350\203\214\346\231\257 */\n"
"    border: 1px solid #dcdfe6; /* \346\267\241\346\267\241\347\232\204\347\201\260\350\211\262\350\276\271\346\241\206 */\n"
"    border-radius: 6px;        /* \347\250\215\345\276\256\345\234\206\346\266\246\347\232\204\350\276\271\350\247\222 */\n"
"    margin-top: 15px;          /* \347\273\231\351\241\266\351\203\250\347\232\204\346\240\207\351\242\230\347\225\231\345\207\272\347\251\272\351\227\264 */\n"
"    font-weight: bold;         /* \346\240\207\351\242\230\345\212\240\347\262\227 */\n"
"    color: #303133;            /* \346\240\207\351\242\230\346\226\207\345\255\227\351\242\234\350\211\262 */\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top left;\n"
"    padding: 0 5px;\n"
"    left: 10px;               /* \346\240\207\351\242\230\347\250\215\345\276\256\345\276\200\345\217\263\351\235\240\344"
                        "\270\200\347\202\271\357\274\214\344\270\215\351\202\243\344\271\210\346\213\245\346\214\244 */\n"
"}"));
        labelValDir = new QLabel(groupBox_2);
        labelValDir->setObjectName("labelValDir");
        labelValDir->setGeometry(QRect(10, 24, 91, 19));
        labelModelPath = new QLabel(groupBox_2);
        labelModelPath->setObjectName("labelModelPath");
        labelModelPath->setGeometry(QRect(10, 84, 91, 19));
        textEditInferenceLog = new QTextEdit(groupBox_2);
        textEditInferenceLog->setObjectName("textEditInferenceLog");
        textEditInferenceLog->setGeometry(QRect(330, 30, 420, 140));
        textEditInferenceLog->setReadOnly(true);
        textEditInferenceLog->setStyleSheet(QString::fromUtf8("QTextEdit {\n"
"    background-color: white;\n"
"    color: #222222;\n"
"}"));
        btnStartInference = new QPushButton(groupBox_2);
        btnStartInference->setObjectName("btnStartInference");
        btnStartInference->setGeometry(QRect(105, 142, 150, 34));
        btnStartInference->setFont(font2);
        lineEditOnnxPath = new QLineEdit(groupBox_2);
        lineEditOnnxPath->setObjectName("lineEditOnnxPath");
        lineEditOnnxPath->setGeometry(QRect(105, 80, 205, 28));
        btnSelectValDir = new QPushButton(groupBox_2);
        btnSelectValDir->setObjectName("btnSelectValDir");
        btnSelectValDir->setGeometry(QRect(105, 50, 130, 28));
        lineEditValDir = new QLineEdit(groupBox_2);
        lineEditValDir->setObjectName("lineEditValDir");
        lineEditValDir->setGeometry(QRect(105, 20, 205, 28));
        btnSelectOnnx = new QPushButton(groupBox_2);
        btnSelectOnnx->setObjectName("btnSelectOnnx");
        btnSelectOnnx->setGeometry(QRect(105, 112, 120, 28));
        btnPrev_2->addTab(tab_3, QString());
        Cpp1Class->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(Cpp1Class);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 894, 26));
        Cpp1Class->setMenuBar(menuBar);
        mainToolBar = new QToolBar(Cpp1Class);
        mainToolBar->setObjectName("mainToolBar");
        Cpp1Class->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(Cpp1Class);
        statusBar->setObjectName("statusBar");
        Cpp1Class->setStatusBar(statusBar);

        retranslateUi(Cpp1Class);

        btnPrev_2->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(Cpp1Class);
    } // setupUi

    void retranslateUi(QMainWindow *Cpp1Class)
    {
        Cpp1Class->setWindowTitle(QCoreApplication::translate("Cpp1Class", "Cpp1", nullptr));
        btnOpenImage->setText(QCoreApplication::translate("Cpp1Class", "\346\211\223\345\274\200\345\233\276\347\211\207", nullptr));
        btnsave1->setText(QCoreApplication::translate("Cpp1Class", "\346\211\223\346\240\207\345\256\214\346\210\220", nullptr));
        btnPrev->setText(QCoreApplication::translate("Cpp1Class", "\344\270\212\344\270\200\345\274\240", nullptr));
        btnNext->setText(QCoreApplication::translate("Cpp1Class", "\344\270\213\344\270\200\345\274\240", nullptr));
        labelClass->setText(QCoreApplication::translate("Cpp1Class", "\347\261\273\345\210\253:", nullptr));
        comboBoxClass->setItemText(0, QCoreApplication::translate("Cpp1Class", "cow", nullptr));
        comboBoxClass->setItemText(1, QCoreApplication::translate("Cpp1Class", "others", nullptr));

        btnZoomIn->setText(QCoreApplication::translate("Cpp1Class", "\346\224\276\345\244\247", nullptr));
        btnZoomOut->setText(QCoreApplication::translate("Cpp1Class", "\347\274\251\345\260\217", nullptr));
        btnRotateImage->setText(QCoreApplication::translate("Cpp1Class", "\346\227\213\350\275\25490\302\260", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableAnnotationInfo->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("Cpp1Class", "\345\233\276\347\211\207\345\220\215", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableAnnotationInfo->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("Cpp1Class", "\346\240\207\346\263\250\346\225\260\351\207\217", nullptr));
        btnAddClass->setText(QCoreApplication::translate("Cpp1Class", "\346\226\260\345\242\236\347\261\273\345\210\253", nullptr));
        btnDeleteClass->setText(QCoreApplication::translate("Cpp1Class", "\345\210\240\351\231\244\347\261\273\345\210\253", nullptr));
        btnPrev_2->setTabText(btnPrev_2->indexOf(tab), QCoreApplication::translate("Cpp1Class", "\346\211\223\346\240\207\351\241\265\351\235\242", nullptr));
        btnStartTrain->setText(QCoreApplication::translate("Cpp1Class", "\345\274\200\345\247\213\350\256\255\347\273\203", nullptr));
        btnStopTrain->setText(QCoreApplication::translate("Cpp1Class", "\345\201\234\346\255\242\350\256\255\347\273\203", nullptr));
        labelLossCurveTitle->setText(QCoreApplication::translate("Cpp1Class", "Loss \346\233\262\347\272\277\357\274\232", nullptr));
        labelLossCurve->setText(QCoreApplication::translate("Cpp1Class", "\350\256\255\347\273\203\347\273\223\346\235\237\345\220\216\346\230\276\347\244\272 loss \346\233\262\347\272\277", nullptr));
        btnSelectData->setText(QCoreApplication::translate("Cpp1Class", "\351\200\211\346\213\251 data.yaml", nullptr));
        btnSelectDataset->setText(QCoreApplication::translate("Cpp1Class", "\351\200\211\346\213\251\346\225\260\346\215\256\351\233\206", nullptr));
        label->setText(QCoreApplication::translate("Cpp1Class", "\350\256\255\347\273\203\351\205\215\347\275\256\357\274\232", nullptr));
        label_2->setText(QCoreApplication::translate("Cpp1Class", "\350\256\255\347\273\203\350\275\256\346\254\241\357\274\232", nullptr));
        label_3->setText(QCoreApplication::translate("Cpp1Class", "batch size\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("Cpp1Class", "\351\205\215\347\275\256\346\235\245\346\272\220\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("Cpp1Class", "\346\227\245\345\277\227\357\274\232", nullptr));
        label_8->setText(QCoreApplication::translate("Cpp1Class", "imgsz\357\274\232", nullptr));
        btnPrev_2->setTabText(btnPrev_2->indexOf(tab_2), QCoreApplication::translate("Cpp1Class", "\350\256\255\347\273\203\351\241\265\351\235\242", nullptr));
        groupBox->setTitle(QCoreApplication::translate("Cpp1Class", "\346\250\241\345\236\213\351\207\217\345\214\226", nullptr));
        btnStartQuant->setText(QCoreApplication::translate("Cpp1Class", "\345\274\200\345\247\213\351\207\217\345\214\226", nullptr));
        comboQuantFormat->setItemText(0, QCoreApplication::translate("Cpp1Class", "ONNX (\351\200\232\347\224\250\346\240\207\345\207\206)", nullptr));
        comboQuantFormat->setItemText(1, QCoreApplication::translate("Cpp1Class", "TensorRT (NVIDIA\345\212\240\351\200\237)", nullptr));

        label_7->setText(QCoreApplication::translate("Cpp1Class", "\345\257\274\345\207\272\346\240\274\345\274\217\357\274\232", nullptr));
        btnSelectWeights->setText(QCoreApplication::translate("Cpp1Class", "\351\200\211\346\213\251best.pt", nullptr));
        label_6->setText(QCoreApplication::translate("Cpp1Class", "\346\250\241\345\236\213\346\235\203\351\207\215(.pt)\357\274\232", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("Cpp1Class", "\346\211\271\351\207\217\346\216\250\347\220\206", nullptr));
        labelValDir->setText(QCoreApplication::translate("Cpp1Class", "\345\233\276\347\211\207\346\226\207\344\273\266\345\244\271\357\274\232", nullptr));
        labelModelPath->setText(QCoreApplication::translate("Cpp1Class", "\346\250\241\345\236\213\346\226\207\344\273\266\357\274\232", nullptr));
        btnStartInference->setText(QCoreApplication::translate("Cpp1Class", "\345\274\200\345\247\213\346\211\271\351\207\217\346\216\250\347\220\206", nullptr));
        btnSelectValDir->setText(QCoreApplication::translate("Cpp1Class", "\351\200\211\346\213\251\351\252\214\350\257\201\351\233\206\346\226\207\344\273\266\345\244\271", nullptr));
        btnSelectOnnx->setText(QCoreApplication::translate("Cpp1Class", "\351\200\211\346\213\251\346\250\241\345\236\213", nullptr));
        btnPrev_2->setTabText(btnPrev_2->indexOf(tab_3), QCoreApplication::translate("Cpp1Class", "\351\207\217\345\214\226\345\222\214\346\216\250\347\220\206", nullptr));
    } // retranslateUi

};

namespace Ui {
    class Cpp1Class: public Ui_Cpp1Class {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CPP1_H

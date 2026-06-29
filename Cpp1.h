#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_Cpp1.h"
#include "AnnotationScene.h"
#include <QProcess> // 【新增】用于调用 Python 进程

class Cpp1 : public QMainWindow {
    Q_OBJECT

public:
    Cpp1(QWidget* parent = nullptr);
    ~Cpp1();

private slots:
    

    void on_btnSelectOnnx_clicked();

    void on_btnSelectValDir_clicked();     // 选择验证集文件夹
    void on_btnStartInference_clicked();   // 开始批量推理

    void on_btnSelectWeights_clicked(); // 选择权重按钮
    void on_btnStartQuant_clicked();    // 开始量化按钮

    // --- 图像标注功能槽函数 ---
    void openImage();
    void saveImage();

    void prevImage();
    void nextImage();
    void zoomInImage();      // 放大当前图片视图
    void zoomOutImage();     // 缩小当前图片视图
    void rotateImageView();  // 顺时针旋转当前图片视图
    void addClass();         // 新增一个标注类别
    void deleteClass();      // 删除当前选中的标注类别

    // --- 模型训练功能槽函数 ---
    void on_btnSelectData_clicked(); // 选择 data.yaml
    void on_btnSelectDataset_clicked(); // 选择数据集文件夹并自动生成 data.yaml
    void on_btnStartTrain_clicked(); // 开始训练
    void on_btnStopTrain_clicked();  // 停止训练

    // --- QProcess 进程通信槽函数 ---
    void readProcessOutput();        // 读取标准输出 (正常日志)
    void readProcessError();         // 读取标准错误 (报错日志)
    void processFinished(int exitCode, QProcess::ExitStatus exitStatus); // 训练结束回调

private:
    void loadImageAtIndex(int index);
    int countCurrentSceneAnnotations() const; // 统计当前画布里的标注框数量
    int countSavedAnnotations(const QString& imagePath) const; // 统计已保存 txt 标签行数
    void updateAnnotationTable(); // 刷新右侧图片-标注数量表格
    void updateCurrentAnnotationRow(); // 只刷新当前图片所在行
    void updateDatasetSplitInfo(const QString& yamlPath); // 显示训练/验证自动划分说明
    void showLossCurve(const QString& imagePath); // 显示训练后的 loss 曲线

    Ui::Cpp1Class ui;
    AnnotationScene* scene;

    QProcess* process; // 控制后台 Python 训练的进程对象
    QString currentImagePath;

    QStringList imageList;       // 存文件夹里所有图片的路径
    int currentImageIndex;       // 当前翻到了第几张
    QString lastLossCurvePath;    // 本次训练生成的 loss 曲线图片路径
};

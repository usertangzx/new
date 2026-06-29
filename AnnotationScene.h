#pragma once

#include <QGraphicsScene>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsRectItem>
#include <QKeyEvent>
#include <QPainterPath>
#include <QPen>

class AnnotationRectItem : public QGraphicsRectItem {
public:
    explicit AnnotationRectItem(QGraphicsItem* parent = nullptr);

    void setClassId(int id); // 设置这个框所属类别编号
    int classId() const;     // 获取这个框所属类别

    // 扩大矩形框可点击范围，方便选中、拖动和缩放
    QPainterPath shape() const override;

protected:
    // 下面这些事件负责：鼠标悬停变光标、拖动边角缩放、拖动框体移动
    void hoverMoveEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    // 当前鼠标抓住的是哪条边/哪个角，用来决定缩放方向
    enum ResizeHandle {
        NoHandle,
        LeftHandle,
        RightHandle,
        TopHandle,
        BottomHandle,
        TopLeftHandle,
        TopRightHandle,
        BottomLeftHandle,
        BottomRightHandle
    };

    ResizeHandle handleAt(const QPointF& pos) const;
    void updateCursor(ResizeHandle handle);

    ResizeHandle activeHandle; // 当前正在拖动的边/角
    QRectF originalRect;       // 鼠标按下瞬间的原始矩形
    QPointF pressPos;          // 鼠标按下时在矩形内部的位置
    int annotationClassId;      // 当前框的类别编号
};

class AnnotationScene : public QGraphicsScene {
    Q_OBJECT

public:
    explicit AnnotationScene(QObject* parent = nullptr);
    void setCurrentClassId(int id); // 设置新画框时默认使用的类别
    int selectedAnnotationClassId() const; // 获取当前选中框的类别
    void setSelectedAnnotationsClassId(int id); // 修改当前选中框的类别
    void removeClassId(int deletedId); // 删除类别后，重排当前画布上的标注框类别编号

protected:
    // 重写鼠标事件
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    QPointF startPoint;             // 记录鼠标按下的起点
    QGraphicsRectItem* currentRect; // 当前正在绘制的框
    bool isDrawing;                 // 是否正在绘制的状态
    int currentClassId;             // 新画出来的框默认使用的类别
};

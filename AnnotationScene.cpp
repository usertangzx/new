#include "AnnotationScene.h"
#include <QColor>
#include <QCursor>
#include <QGraphicsSceneHoverEvent>
#include <QList>
#include <QTransform>

AnnotationRectItem::AnnotationRectItem(QGraphicsItem* parent)
    : QGraphicsRectItem(parent), activeHandle(NoHandle), annotationClassId(0)
{
    // 新建的标注框默认支持选中、拖动，并接收鼠标悬停事件
    setPen(QPen(Qt::red, 8));
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable);//框同时可以被选中和被拖动
    setAcceptHoverEvents(true);
}

void AnnotationRectItem::setClassId(int id)
{
    annotationClassId = qMax(0, id);

    // 不同类别使用不同颜色；类别很多时按颜色表循环使用
    static const QList<QColor> classColors = {
        Qt::red,
        Qt::blue,
        QColor(0, 160, 0),
        QColor(255, 140, 0),
        Qt::magenta,
        Qt::cyan,
        QColor(128, 0, 128),
        QColor(128, 64, 0)
    };
    setPen(QPen(classColors[annotationClassId % classColors.size()], 8));
}

int AnnotationRectItem::classId() const
{
    return annotationClassId;
}

QPainterPath AnnotationRectItem::shape() const
{
    // 告诉 Qt：整个矩形区域都可以响应鼠标，不只是边框那几像素
    QPainterPath path;
    path.addRect(rect().normalized());
    return path;
}

AnnotationRectItem::ResizeHandle AnnotationRectItem::handleAt(const QPointF& pos) const
{
    // 鼠标离边/角 10 像素以内，就认为用户想缩放这个框
    const qreal handleSize = 10.0;
    QRectF r = rect().normalized();
    bool left = qAbs(pos.x() - r.left()) <= handleSize;
    bool right = qAbs(pos.x() - r.right()) <= handleSize;
    bool top = qAbs(pos.y() - r.top()) <= handleSize;
    bool bottom = qAbs(pos.y() - r.bottom()) <= handleSize;

    if (left && top) return TopLeftHandle;
    if (right && top) return TopRightHandle;
    if (left && bottom) return BottomLeftHandle;
    if (right && bottom) return BottomRightHandle;
    if (left) return LeftHandle;
    if (right) return RightHandle;
    if (top) return TopHandle;
    if (bottom) return BottomHandle;
    return NoHandle;
}

void AnnotationRectItem::updateCursor(ResizeHandle handle)
{
    // 根据鼠标所在边/角切换光标，给用户一个“可以缩放”的提示
    switch (handle) {
    case TopLeftHandle:
    case BottomRightHandle:
        setCursor(Qt::SizeFDiagCursor);
        break;
    case TopRightHandle:
    case BottomLeftHandle:
        setCursor(Qt::SizeBDiagCursor);
        break;
    case LeftHandle:
    case RightHandle:
        setCursor(Qt::SizeHorCursor);
        break;
    case TopHandle:
    case BottomHandle:
        setCursor(Qt::SizeVerCursor);
        break;
    default:
        setCursor(Qt::SizeAllCursor);
        break;
    }
}

void AnnotationRectItem::hoverMoveEvent(QGraphicsSceneHoverEvent* event)
{
    updateCursor(handleAt(event->pos()));
    QGraphicsRectItem::hoverMoveEvent(event);
}

void AnnotationRectItem::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
{
    unsetCursor();
    QGraphicsRectItem::hoverLeaveEvent(event);
}

void AnnotationRectItem::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        // 记录按下时的状态，后续拖动缩放都基于这个原始矩形计算
        activeHandle = handleAt(event->pos());
        originalRect = rect();
        pressPos = event->pos();
        setSelected(true);

        if (activeHandle != NoHandle) {
            event->accept();
            return;
        }
    }

    QGraphicsRectItem::mousePressEvent(event);
}

void AnnotationRectItem::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    if (activeHandle == NoHandle) {
        // 没抓住边角时，交给 Qt 默认逻辑处理，也就是移动整个框
        QGraphicsRectItem::mouseMoveEvent(event);
        return;
    }

    // 抓住边角时，自己计算新的矩形尺寸
    QPointF delta = event->pos() - pressPos;
    QRectF newRect = originalRect;

    switch (activeHandle) {
    case LeftHandle:
    case TopLeftHandle:
    case BottomLeftHandle:
        newRect.setLeft(originalRect.left() + delta.x());
        break;
    default:
        break;
    }

    switch (activeHandle) {
    case RightHandle:
    case TopRightHandle:
    case BottomRightHandle:
        newRect.setRight(originalRect.right() + delta.x());
        break;
    default:
        break;
    }

    switch (activeHandle) {
    case TopHandle:
    case TopLeftHandle:
    case TopRightHandle:
        newRect.setTop(originalRect.top() + delta.y());
        break;
    default:
        break;
    }

    switch (activeHandle) {
    case BottomHandle:
    case BottomLeftHandle:
    case BottomRightHandle:
        newRect.setBottom(originalRect.bottom() + delta.y());
        break;
    default:
        break;
    }

    setRect(newRect.normalized());
    event->accept();
}

void AnnotationRectItem::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    activeHandle = NoHandle;
    QGraphicsRectItem::mouseReleaseEvent(event);
}

AnnotationScene::AnnotationScene(QObject* parent)
    : QGraphicsScene(parent), currentRect(nullptr), isDrawing(false), currentClassId(0)
{
}

void AnnotationScene::setCurrentClassId(int id)
{
    currentClassId = qMax(0, id);
}

int AnnotationScene::selectedAnnotationClassId() const//获取当前选中框的类别id
{
    for (QGraphicsItem* item : selectedItems()) {
        AnnotationRectItem* rectItem = dynamic_cast<AnnotationRectItem*>(item);
        if (rectItem) {
            return rectItem->classId();
        }
    }
    return currentClassId;
}

void AnnotationScene::setSelectedAnnotationsClassId(int id)
{
    currentClassId = qMax(0, id);

    // 如果当前选中了框，切换下拉框时顺便修改这些框的类别
    for (QGraphicsItem* item : selectedItems()) {
        AnnotationRectItem* rectItem = dynamic_cast<AnnotationRectItem*>(item);
        if (rectItem) {
            rectItem->setClassId(id);
        }
    }
}

void AnnotationScene::removeClassId(int deletedId)
{
    if (deletedId < 0) {
        return;
    }

    // 删除类别后，让当前画布上的框继续使用连续的类别编号
    // 原来属于被删类别的框归到 0；比它大的类别编号整体前移一位
    for (QGraphicsItem* item : items()) {
        AnnotationRectItem* rectItem = dynamic_cast<AnnotationRectItem*>(item);
        if (!rectItem) {
            continue;
        }

        int classId = rectItem->classId();
        if (classId == deletedId) {
            rectItem->setClassId(0);
        }
        else if (classId > deletedId) {
            rectItem->setClassId(classId - 1);
        }
    }

    if (currentClassId == deletedId) {
        currentClassId = 0;
    }
    else if (currentClassId > deletedId) {
        currentClassId--;
    }
}

void AnnotationScene::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        // 如果点到已有标注框，就让标注框自己处理移动/缩放，不再新建框
        QGraphicsItem* clickedItem = itemAt(event->scenePos(), QTransform());
        if (clickedItem && clickedItem->type() == QGraphicsRectItem::Type) {
            QGraphicsScene::mousePressEvent(event);
            return;
        }

        // 没点到已有框，才开始绘制一个新的矩形标注框
        isDrawing = true;
        startPoint = event->scenePos();
        AnnotationRectItem* rectItem = new AnnotationRectItem();
        rectItem->setClassId(currentClassId);
        currentRect = rectItem;
        addItem(currentRect);
        event->accept();
        return;
    }

    QGraphicsScene::mousePressEvent(event);
}

void AnnotationScene::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    if (isDrawing && currentRect) {
        // 鼠标拖动时动态更新新框的左上角和宽高
        QPointF currentPoint = event->scenePos();

        qreal x = qMin(startPoint.x(), currentPoint.x());
        qreal y = qMin(startPoint.y(), currentPoint.y());
        qreal w = qAbs(startPoint.x() - currentPoint.x());
        qreal h = qAbs(startPoint.y() - currentPoint.y());

        currentRect->setRect(x, y, w, h);
        event->accept();
        return;
    }

    QGraphicsScene::mouseMoveEvent(event);
}

void AnnotationScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && isDrawing) {
        isDrawing = false;
        // 太小的误触框直接丢掉，避免保存出几乎看不见的标注
        if (currentRect && (currentRect->rect().width() < 3 || currentRect->rect().height() < 3)) {
            removeItem(currentRect);
            delete currentRect;
        }
        currentRect = nullptr;
        event->accept();
        return;
    }

    QGraphicsScene::mouseReleaseEvent(event);
}

void AnnotationScene::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        // 删除当前选中的所有矩形标注框
        const QList<QGraphicsItem*> itemsToDelete = selectedItems();
        for (QGraphicsItem* item : itemsToDelete) {
            if (item->type() == QGraphicsRectItem::Type) {
                removeItem(item);
                delete item;
            }
        }
        event->accept();
        return;
    }

    QGraphicsScene::keyPressEvent(event);
}

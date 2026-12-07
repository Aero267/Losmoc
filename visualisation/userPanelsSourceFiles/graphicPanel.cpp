#include "..\\userPanelsHeaderFiles\\graphicPanel.h"
#include "..\\..\\logic\\geometryModule\\header\\square.h"
#include "..\\..\\logic\\geometryModule\\header\\rectangle.h"
#include "..\\..\\logic\\geometryModule\\header\\circle.h"
#include "..\\..\\logic\\geometryModule\\header\\line.h"

#include <QVBoxLayout>
#include <QGraphicsRectItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsPathItem>
#include <QGraphicsLineItem>
#include <QPainterPath>
#include <QPen>
#include <QBrush>
#include <QDebug>

GraphicPanel::GraphicPanel(QWidget *parent) : QWidget(parent) {
    setupUI();
}

void GraphicPanel::setupUI() {
    scene = new QGraphicsScene(this);

    view = new QGraphicsView(scene);
    view->setRenderHint(QPainter::Antialiasing);
    view->setBackgroundBrush(Qt::white);
    view->setAlignment(Qt::AlignCenter);
    view->setDragMode(QGraphicsView::NoDrag);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(view);
    setLayout(layout);
}

void GraphicPanel::buildAll(const QList<Primitive*> &primitives) {
    scene->clear();

    for (Primitive *p : primitives) {
        if (!p) continue;

        const QString type = p->getClassType();
        if (type == "Квадрат")               buildSquare(dynamic_cast<Square*>(p));
        else if (type == "Прямоугольник")    buildRectangle(dynamic_cast<Rectangle*>(p));
        else if (type == "Круг")             buildCircle(dynamic_cast<Circle*>(p));
        else if (type == "Линия")            buildLine(dynamic_cast<Line*>(p));
        else qDebug() << "GraphicPanel: тип не поддержан:" << type;
    }

    // Mesh-слой поверх геометрии (если сетка построена)
    if (meshVisible && !currentMesh.isEmpty())
        drawMeshItems(currentMesh, meshShowNodes, meshShowCells);

    fitViewToItems();
}

// ------------------------------------------------------------------- MESH

void GraphicPanel::showMesh(const MeshData &mesh, bool showNodes, bool showCells) {
    currentMesh = mesh;
    meshVisible = !mesh.isEmpty();
    meshShowNodes = showNodes;
    meshShowCells = showCells;

    // Пересобираем сцену целиком (геометрия + сетка).
    // Список примитивов нам неизвестен — просим пересборку через сигнал
    // MainWindow -> buildAll(primitives), который сам вызовет drawMeshItems.
    emit meshDisplayRequested();
}

void GraphicPanel::clearMesh() {
    currentMesh.clear();
    meshVisible = false;
    emit meshDisplayRequested();
}

void GraphicPanel::drawMeshItems(const MeshData &mesh, bool showNodes, bool showCells) {
    if (mesh.isEmpty()) return;

    const int nx = mesh.nx, ny = mesh.ny;
    const double yFlip = -1.0;  // физическая Y вверх -> scene Y вниз

    // --- линии сетки одним QPainterPath (быстро даже на сотнях тысяч рёбер) ---
    if (showCells) {
        QPainterPath gridPath;
        // вертикальные линии вдоль столбцов узлов
        for (int i = 0; i < nx; ++i) {
            const double x = mesh.nodes[i].x();
            gridPath.moveTo(x, yFlip * mesh.ymin);
            gridPath.lineTo(x, yFlip * mesh.ymax);
        }
        // горизонтальные
        for (int j = 0; j < ny; ++j) {
            const double y = yFlip * mesh.nodes[j * nx].y();
            gridPath.moveTo(mesh.xmin, y);
            gridPath.lineTo(mesh.xmax, y);
        }
        QGraphicsPathItem *gi = new QGraphicsPathItem(gridPath);
        QPen pen(QColor(80, 80, 80, 120));
        pen.setCosmetic(true);
        gi->setPen(pen);
        gi->setBrush(Qt::NoBrush);
        gi->setZValue(5);
        scene->addItem(gi);
    }

    // --- узлы: активные рисуем точками, удалённые — крестиками/серыми ---
    if (showNodes) {
        const double r = qMax((mesh.xmax - mesh.xmin) / qMax(nx - 1, 1),
                              (mesh.ymax - mesh.ymin) / qMax(ny - 1, 1)) * 0.06;

        QPainterPath activePath, removedPath;
        for (int k = 0; k < mesh.nodes.size(); ++k) {
            const QPointF &pt = mesh.nodes[k];
            const QRectF dot(pt.x() - r, yFlip * pt.y() - r, 2 * r, 2 * r);
            if (mesh.nodeMask.value(k, 1))
                activePath.addEllipse(dot);
            else
                removedPath.addEllipse(dot);
        }

        if (!activePath.isEmpty()) {
            QGraphicsPathItem *ai = new QGraphicsPathItem(activePath);
            ai->setPen(Qt::NoPen);
            ai->setBrush(QColor(0, 90, 200));
            ai->setZValue(6);
            scene->addItem(ai);
        }
        if (!removedPath.isEmpty()) {
            QGraphicsPathItem *ri = new QGraphicsPathItem(removedPath);
            ri->setPen(Qt::NoPen);
            ri->setBrush(QColor(220, 60, 60, 140));
            ri->setZValue(6);
            scene->addItem(ri);
        }
    }
}

void GraphicPanel::fitViewToItems() {
    if (scene->items().isEmpty()) {
        view->resetTransform();
        return;
    }

    QRectF bbox = scene->itemsBoundingRect();
    if (bbox.width()  < 0.01) bbox.setWidth(1.0);
    if (bbox.height() < 0.01) bbox.setHeight(1.0);

    double margin = qMax(bbox.width(), bbox.height()) * 0.1;
    if (margin < 0.5) margin = 0.5;
    bbox.adjust(-margin, -margin, margin, margin);

    view->fitInView(bbox, Qt::KeepAspectRatio);
}

void GraphicPanel::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    fitViewToItems();
}

// ---------------------------------------------------------------- SQUARE

void GraphicPanel::buildSquare(Square *square) {
    if (!square) return;

    const double side = square->getSideLength();
    if (side <= 0.0) {
        qDebug() << "GraphicPanel: квадрат" << square->getLabel()
                 << "со стороной <= 0, пропускаем";
        return;
    }

    const double x = square->getX();
    const double y = square->getY();

    double sceneX, sceneY;
    if (square->getCenter() == "В центре") {
        sceneX = x - side / 2.0;
        sceneY = -y - side / 2.0;
    } else {
        sceneX = x;
        sceneY = -y - side;
    }

    QGraphicsRectItem *item = new QGraphicsRectItem(0, 0, side, side);
    QPen pen(Qt::black);
    pen.setCosmetic(true);
    item->setPen(pen);

    if (square->getType() == "Только границы") item->setBrush(Qt::NoBrush);
    else                                       item->setBrush(Qt::green);

    item->setPos(sceneX, sceneY);
    item->setTransformOriginPoint(side / 2.0, side / 2.0);
    item->setRotation(square->getRotation());
    item->setFlag(QGraphicsItem::ItemIsSelectable);

    scene->addItem(item);
}

// ------------------------------------------------------------- RECTANGLE

void GraphicPanel::buildRectangle(Rectangle *rectangle) {
    if (!rectangle) return;

    const double w = rectangle->getWidth();
    const double h = rectangle->getHeight();
    if (w <= 0.0 || h <= 0.0) {
        qDebug() << "GraphicPanel: прямоугольник" << rectangle->getLabel()
                 << "с нулевой шириной/высотой, пропускаем";
        return;
    }

    const double x = rectangle->getX();
    const double y = rectangle->getY();

    double sceneX, sceneY;
    if (rectangle->getCenter() == "В центре") {
        sceneX = x - w / 2.0;
        sceneY = -y - h / 2.0;
    } else {
        sceneX = x;
        sceneY = -y - h;
    }

    QGraphicsRectItem *item = new QGraphicsRectItem(0, 0, w, h);
    QPen pen(Qt::black);
    pen.setCosmetic(true);
    item->setPen(pen);

    if (rectangle->getType() == "Только границы") item->setBrush(Qt::NoBrush);
    else                                          item->setBrush(Qt::blue);

    item->setPos(sceneX, sceneY);
    item->setTransformOriginPoint(w / 2.0, h / 2.0);
    item->setRotation(rectangle->getRotation());
    item->setFlag(QGraphicsItem::ItemIsSelectable);

    scene->addItem(item);
}

// ---------------------------------------------------------------- CIRCLE

void GraphicPanel::buildCircle(Circle *circle) {
    if (!circle) return;

    const double r = circle->getRadius();
    if (r <= 0.0) {
        qDebug() << "GraphicPanel: круг" << circle->getLabel()
                 << "с радиусом <= 0, пропускаем";
        return;
    }

    const double x = circle->getX();
    const double y = circle->getY();

    // Центр круга в scene-координатах
    double cx, cy;
    if (circle->getCenter() == "В центре") {
        cx = x;
        cy = -y;
    } else {
        // (x, y) — «угол», круг смещается на радиус вправо и (по физике) вверх
        cx = x + r;
        cy = -y - r;
    }

    const double sector   = circle->getSectorAngle();
    const double rotation = circle->getRotation();

    const bool isFullCircle = (sector <= 0.0 || sector >= 360.0);

    QAbstractGraphicsShapeItem *item = nullptr;

    if (isFullCircle) {
        QGraphicsEllipseItem *ell = new QGraphicsEllipseItem(-r, -r, 2 * r, 2 * r);
        // Для полного круга вращение визуально не меняет ничего,
        // но применяем — вдруг пригодится для будущих маркеров.
        ell->setRotation(rotation);
        item = ell;
    } else {
        // Сектор: начало в центре, дуга, обратно в центр.
        // В Qt arcTo: 0° = 3 часа, положительный угол = против часовой стрелки.
        QPainterPath path;
        path.moveTo(0, 0);
        path.arcTo(QRectF(-r, -r, 2 * r, 2 * r), rotation, sector);
        path.closeSubpath();

        QGraphicsPathItem *pi = new QGraphicsPathItem(path);
        item = pi;
        // rotation уже учтён в startAngle — отдельный setRotation не нужен.
    }

    QPen pen(Qt::black);
    pen.setCosmetic(true);
    item->setPen(pen);

    if (circle->getType() == "Только границы") item->setBrush(Qt::NoBrush);
    else                                       item->setBrush(Qt::red);

    item->setPos(cx, cy);
    item->setFlag(QGraphicsItem::ItemIsSelectable);

    scene->addItem(item);
}

// ------------------------------------------------------------------ LINE

void GraphicPanel::buildLine(Line *line) {
    if (!line) return;

    const double x1 = line->getStartPointX();
    const double y1 = line->getStartPointY();
    const double x2 = line->getEndPointX();
    const double y2 = line->getEndPointY();

    if (qFuzzyCompare(x1, x2) && qFuzzyCompare(y1, y2)) {
        qDebug() << "GraphicPanel: линия" << line->getLabel()
                 << "с нулевой длиной, пропускаем";
        return;
    }

    QGraphicsLineItem *item =
        new QGraphicsLineItem(x1, -y1, x2, -y2);

    QPen pen(Qt::black);
    pen.setCosmetic(true);
    pen.setWidth(2);              // чуть толще, чтобы 1-пиксельная линия была видна
    item->setPen(pen);
    item->setFlag(QGraphicsItem::ItemIsSelectable);

    scene->addItem(item);
}
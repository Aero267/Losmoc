#include "..\\header\\CartesianMeshGenerator.h"
#include "..\\..\\geometryModule\\header\\primitive.h"
#include "..\\..\\geometryModule\\header\\circle.h"
#include "..\\..\\geometryModule\\header\\rectangle.h"
#include "..\\..\\geometryModule\\header\\square.h"

#include <QtMath>
#include <algorithm>

CartesianMeshGenerator::CartesianMeshGenerator(QObject *parent)
    : QObject(parent)
{
}

// ------------------------------------------------ УРОВЕНЬ 1: равномерная сетка

MeshData CartesianMeshGenerator::buildUniformGrid(const MeshParams &params) const
{
    MeshData mesh;
    if (!params.isValid())
        return mesh;

    mesh.params = params;
    mesh.xmin = params.xmin; mesh.xmax = params.xmax;
    mesh.ymin = params.ymin; mesh.ymax = params.ymax;
    mesh.nx = params.nx;
    mesh.ny = params.ny;

    const int nx = params.nx, ny = params.ny;
    const double hx = params.hx(), hy = params.hy();

    // Узлы: индекс = j*nx + i (row-major, j — снизу вверх)
    mesh.nodes.resize(nx * ny);
    for (int j = 0; j < ny; ++j) {
        const double y = params.ymin + j * hy;
        for (int i = 0; i < nx; ++i)
            mesh.nodes[j * nx + i] = QPointF(params.xmin + i * hx, y);
    }

    // Пока все активны
    mesh.nodeMask.fill(1, nx * ny);
    mesh.cellMask.fill(1, (nx - 1) * (ny - 1));

    mesh.activeNodes = nx * ny;
    mesh.activeCells = (nx - 1) * (ny - 1);
    mesh.removedCells = 0;

    return mesh;
}

// --------------------------------------- УРОВЕНЬ 2: вырезание тела-круга

void CartesianMeshGenerator::cutCircleBody(MeshData &mesh,
                                           double cx, double cy, double r)
{
    if (mesh.isEmpty() || r <= 0.0) return;

    const int nx = mesh.nx, ny = mesh.ny;
    const double r2 = r * r;

    auto insideCircle = [&](double x, double y) {
        const double dx = x - cx, dy = y - cy;
        return (dx * dx + dy * dy) <= r2;
    };

    // Узлы внутри круга удаляем
    for (int k = 0; k < mesh.nodes.size(); ++k) {
        if (mesh.nodeMask[k] && insideCircle(mesh.nodes[k].x(), mesh.nodes[k].y())) {
            mesh.nodeMask[k] = 0;
            --mesh.activeNodes;
        }
    }

    // Ячейки: удаляем, если её центр внутри круга (staircase-граница).
    const double hx = (nx > 1) ? (mesh.xmax - mesh.xmin) / (nx - 1) : 0.0;
    const double hy = (ny > 1) ? (mesh.ymax - mesh.ymin) / (ny - 1) : 0.0;

    for (int j = 0; j < ny - 1; ++j) {
        for (int i = 0; i < nx - 1; ++i) {
            const int c = j * (nx - 1) + i;
            if (!mesh.cellMask[c]) continue;
            const double xc = mesh.xmin + (i + 0.5) * hx;
            const double yc = mesh.ymin + (j + 0.5) * hy;
            if (insideCircle(xc, yc)) {
                mesh.cellMask[c] = 0;
                --mesh.activeCells;
                ++mesh.removedCells;
            }
        }
    }
}

// ----------------------------- УРОВЕНЬ 2: вырезание повёрнутого прямоугольника

void CartesianMeshGenerator::cutRectBody(MeshData &mesh, double cx, double cy,
                                         double w, double h, double angleDeg)
{
    if (mesh.isEmpty() || w <= 0.0 || h <= 0.0) return;

    const int nx = mesh.nx, ny = mesh.ny;
    const double ang = qDegreesToRadians(angleDeg);
    const double ca = std::cos(-ang), sa = std::sin(-ang);

    auto insideRect = [&](double x, double y) {
        // Обратный поворот точки вокруг центра тела
        const double dx = x - cx, dy = y - cy;
        const double lx = dx * ca - dy * sa;
        const double ly = dx * sa + dy * ca;
        return (std::abs(lx) <= w / 2.0) && (std::abs(ly) <= h / 2.0);
    };

    for (int k = 0; k < mesh.nodes.size(); ++k) {
        if (mesh.nodeMask[k] && insideRect(mesh.nodes[k].x(), mesh.nodes[k].y())) {
            mesh.nodeMask[k] = 0;
            --mesh.activeNodes;
        }
    }

    const double hx = (nx > 1) ? (mesh.xmax - mesh.xmin) / (nx - 1) : 0.0;
    const double hy = (ny > 1) ? (mesh.ymax - mesh.ymin) / (ny - 1) : 0.0;

    for (int j = 0; j < ny - 1; ++j) {
        for (int i = 0; i < nx - 1; ++i) {
            const int c = j * (nx - 1) + i;
            if (!mesh.cellMask[c]) continue;
            const double xc = mesh.xmin + (i + 0.5) * hx;
            const double yc = mesh.ymin + (j + 0.5) * hy;
            if (insideRect(xc, yc)) {
                mesh.cellMask[c] = 0;
                --mesh.activeCells;
                ++mesh.removedCells;
            }
        }
    }
}

// --------------------------------------------------------------- Полный цикл

MeshData CartesianMeshGenerator::generate(const MeshParams &params,
                                          const QList<Primitive*> &primitives,
                                          QStringList *errorOut) const
{
    if (!params.isValid()) {
        if (errorOut)
            *errorOut << QStringLiteral(
                "Сетка: невалидные параметры области (xmax>xmin, ymax>ymin, nx>=2, ny>=2)");
        return MeshData();
    }

    // Уровень 1
    MeshData mesh = buildUniformGrid(params);

    // Уровень 2: вырезаем все примитивы с ролью Body
    for (Primitive *p : primitives) {
        if (!p || !p->isCuttingBody()) continue;

        const QString type = p->getClassType();
        if (type == QLatin1String("Круг")) {
            Circle *c = dynamic_cast<Circle*>(p);
            if (c && c->getRadius() > 0.0)
                cutCircleBody(mesh, c->getX(), c->getY(), c->getRadius());
        } else if (type == QLatin1String("Прямоугольник")) {
            Rectangle *r = dynamic_cast<Rectangle*>(p);
            if (r && r->getWidth() > 0.0 && r->getHeight() > 0.0)
                cutRectBody(mesh, r->getX(), r->getY(),
                            r->getWidth(), r->getHeight(), r->getRotation());
        } else if (type == QLatin1String("Квадрат")) {
            Square *s = dynamic_cast<Square*>(p);
            if (s && s->getSideLength() > 0.0)
                cutRectBody(mesh, s->getX(), s->getY(),
                            s->getSideLength(), s->getSideLength(), s->getRotation());
        }
        // Линии и прочие на сетку пока не влияют.
    }

    emit meshBuilt(mesh.nodes.size(), mesh.activeNodes,
                   mesh.cellCount(), mesh.activeCells);
    return mesh;
}

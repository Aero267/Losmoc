#ifndef CARTESIANMESHGENERATOR_H
#define CARTESIANMESHGENERATOR_H

#include "MeshData.h"
#include "MeshParams.h"

#include <QObject>
#include <QList>
#include <QStringList>

class Primitive;

// Генератор равномерной прямоугольной (декартовой) сетки для метода
// конечных разностей.
//
// Уровень 1: buildUniformGrid — равномерные узлы в прямоугольнике области.
// Уровень 2: cutCircleBody / cutRectBody / generate — удаление узлов и
//            ячеек, попадающих внутрь тел (круг, прямоугольник), из
//            исходной равномерной сетки. Остальные ячейки остаются.
class CartesianMeshGenerator : public QObject
{
    Q_OBJECT
public:
    explicit CartesianMeshGenerator(QObject *parent = nullptr);

    // --- уровень 1 ---
    // Строит только равномерную сетку (все узлы/ячейки активны).
    MeshData buildUniformGrid(const MeshParams &params) const;

    // --- уровень 2 (вырезание отдельных тел) ---
    // Удаляет ячейки, центр которых внутри круга, и узлы внутри круга.
    static void cutCircleBody(MeshData &mesh, double cx, double cy, double r);
    // Удаляет ячейки/узлы внутри повёрнутого прямоугольника (w,h — размеры,
    // angleDeg — против часовой, вокруг центра (cx,cy)).
    static void cutRectBody(MeshData &mesh, double cx, double cy,
                            double w, double h, double angleDeg = 0.0);

    // --- полный цикл ---
    // params — границы области и число узлов;
    // primitives — список примитивов геометрии. Примитивы с ролью Body
    // вырезаются из сетки. Возвращает готовый MeshData; при невалидных
    // параметрах возвращает пустой MeshData (и заполняет errorOut).
    MeshData generate(const MeshParams &params,
                      const QList<Primitive*> &primitives,
                      QStringList *errorOut = nullptr) const;

signals:
    // Для панели логов
    void meshBuilt(int totalNodes, int activeNodes,
                   int totalCells, int activeCells) const;
};

#endif // CARTESIANMESHGENERATOR_H

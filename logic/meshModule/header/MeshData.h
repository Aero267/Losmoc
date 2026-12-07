#ifndef MESHDATA_H
#define MESHDATA_H

#include "MeshParams.h"

#include <QPointF>
#include <QVector>
#include <QtGlobal>

// Результат построения сетки. Это же — контракт передачи данных
// решателю (FDM) научного руководителя: узлы + маска активных ячеек.
struct MeshData
{
    // -------- параметры, по которым построена сетка --------
    MeshParams params;
    double xmin = 0, xmax = 0, ymin = 0, ymax = 0;
    int nx = 0, ny = 0;

    // -------- уровень 1: равномерные узлы --------
    // Все узлы прямоугольной сетки, индекс = j*nx + i (row-major, снизу вверх).
    QVector<QPointF> nodes;

    // -------- уровень 2: вырезание тел --------
    // Флаг каждой ЯЧЕЙКИ (их (nx-1)*(ny-1)):
    //   1 = активная ячейка (внутри расчётной области, вне тел),
    //   0 = удалена (пересекает вырезанное тело / вне области).
    QVector<quint8> cellMask;

    // Флаг каждого УЗЛА: 1 = узел активен (не внутри тела).
    QVector<quint8> nodeMask;

    // -------- статистика --------
    int activeCells = 0;
    int removedCells = 0;
    int activeNodes = 0;

    bool isEmpty() const { return nodes.isEmpty(); }
    void clear()
    {
        nodes.clear();
        cellMask.clear();
        nodeMask.clear();
        activeCells = removedCells = activeNodes = 0;
        nx = ny = 0;
        xmin = xmax = ymin = ymax = 0;
    }

    int cellCount() const { return qMax(0, (nx - 1)) * qMax(0, (ny - 1)); }
};

#endif // MESHDATA_H

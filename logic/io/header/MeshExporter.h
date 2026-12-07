#ifndef MESHEXPORTER_H
#define MESHEXPORTER_H

#include "..\\meshModule\\header\\MeshData.h"

#include <QObject>
#include <QString>

// Экспорт сетки для решателя научного руководителя и внешних пакетов.
// Форматы: CSV (x, y, nodeActive, cellActive...) и VTK UnstructuredPoints
// (открывается в ParaView). Никаких сторонних зависимостей.
class MeshExporter : public QObject
{
    Q_OBJECT
public:
    explicit MeshExporter(QObject *parent = nullptr);

    bool exportCsv(const MeshData &mesh, const QString &filePath,
                   QString *errorOut = nullptr) const;

    // VTK UNSTRUCTURED_POINTS: активные узлы как точки, скаляр CellActive
    bool exportVtk(const MeshData &mesh, const QString &filePath,
                   QString *errorOut = nullptr) const;

    static QString csvToString(const MeshData &mesh);
    static QString vtkToString(const MeshData &mesh);
};

#endif // MESHEXPORTER_H

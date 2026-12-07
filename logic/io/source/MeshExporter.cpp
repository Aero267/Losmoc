#include "..\\header\\MeshExporter.h"

#include <QFile>
#include <QTextStream>
#include <QLocale>

MeshExporter::MeshExporter(QObject *parent) : QObject(parent) {}

QString MeshExporter::csvToString(const MeshData &mesh)
{
    QString s;
    QTextStream out(&s);
    out.setLocale(QLocale::c()); // точка как разделитель, для решателя/Fortran/Python

    out << "# Losmoc cartesian mesh (FDM)\n";
    out << "# nx,ny = " << mesh.nx << "," << mesh.ny << "\n";
    out << "# bounds = " << mesh.xmin << " " << mesh.xmax << " "
        << mesh.ymin << " " << mesh.ymax << "\n";
    out << "# index,i,j,x,y,nodeActive\n";
    for (int k = 0; k < mesh.nodes.size(); ++k) {
        const int i = k % mesh.nx;
        const int j = k / mesh.nx;
        out << k << "," << i << "," << j << ","
            << mesh.nodes[k].x() << "," << mesh.nodes[k].y() << ","
            << int(mesh.nodeMask.value(k, 1)) << "\n";
    }
    return s;
}

QString MeshExporter::vtkToString(const MeshData &mesh)
{
    QString s;
    QTextStream out(&s);
    out.setLocale(QLocale::c());

    out << "# vtk DataFile Version 3.0\n";
    out << "Losmoc cartesian mesh\n";
    out << "ASCII\n";
    out << "DATASET UNSTRUCTURED_GRID\n";
    out << "POINTS " << mesh.nodes.size() << " double\n";
    for (const QPointF &p : mesh.nodes)
        out << p.x() << " " << p.y() << " 0.0\n";

    // Активные узлы как VTK_VERTEX (1 точка на элемент) — просто и совместимо.
    int nActive = 0;
    for (int k = 0; k < mesh.nodeMask.size(); ++k)
        if (mesh.nodeMask[k]) ++nActive;

    out << "CELLS " << nActive << " " << 2 * nActive << "\n";
    for (int k = 0; k < mesh.nodeMask.size(); ++k)
        if (mesh.nodeMask[k]) out << "1 " << k << "\n";

    out << "CELL_TYPES " << nActive << "\n";
    for (int k = 0; k < mesh.nodeMask.size(); ++k)
        if (mesh.nodeMask[k]) out << "1\n"; // VTK_VERTEX

    out << "POINT_DATA " << mesh.nodes.size() << "\n";
    out << "SCALARS NodeActive int 1\n";
    out << "LOOKUP_TABLE default\n";
    for (int k = 0; k < mesh.nodes.size(); ++k)
        out << int(mesh.nodeMask.value(k, 1)) << "\n";

    return s;
}

bool MeshExporter::exportCsv(const MeshData &mesh, const QString &filePath,
                             QString *errorOut) const
{
    if (mesh.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("Экспорт: сетка пуста");
        return false;
    }
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorOut) *errorOut = QStringLiteral("Экспорт: не удалось открыть %1").arg(filePath);
        return false;
    }
    QTextStream out(&f);
    out << csvToString(mesh);
    f.close();
    return true;
}

bool MeshExporter::exportVtk(const MeshData &mesh, const QString &filePath,
                             QString *errorOut) const
{
    if (mesh.isEmpty()) {
        if (errorOut) *errorOut = QStringLiteral("Экспорт: сетка пуста");
        return false;
    }
    QFile f(filePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) {
        if (errorOut) *errorOut = QStringLiteral("Экспорт: не удалось открыть %1").arg(filePath);
        return false;
    }
    QTextStream out(&f);
    out << vtkToString(mesh);
    f.close();
    return true;
}

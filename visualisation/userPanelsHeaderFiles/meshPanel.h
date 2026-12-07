#ifndef MESHPANEL_H
#define MESHPANEL_H

#include "..\\..\\logic\\meshModule\\header\\MeshParams.h"

#include <QWidget>

class QDoubleSpinBox;
class QSpinBox;
class QCheckBox;
class LosmocPushButton;
class QGridLayout;

// Панель параметров сетки (аналог узла Mesh в дереве COMSOL).
// Находится в левой колонке под списком элементов.
class MeshPanel: public QWidget{
    Q_OBJECT
public:
    explicit MeshPanel(QWidget *parent = nullptr);

    MeshParams currentParams() const;
    bool isShowNodes() const;
    bool isShowCells() const;

signals:
    void buildMeshRequested(const MeshParams &params);
    void removeMeshRequested();
    void exportMeshRequested(const MeshParams &params);

public slots:
    // Автоподстройка границ области по примитиву с ролью «Область расчёта»
    void setDomainBounds(double xmin, double xmax, double ymin, double ymax);

private:
    void setupUI();

    QGridLayout *grid;
    QDoubleSpinBox *xminSpin;
    QDoubleSpinBox *xmaxSpin;
    QDoubleSpinBox *yminSpin;
    QDoubleSpinBox *ymaxSpin;
    QSpinBox *nxSpin;
    QSpinBox *nySpin;
    QCheckBox *showNodesCheck;
    QCheckBox *showCellsCheck;

    LosmocPushButton *buildButton;
    LosmocPushButton *removeButton;
    LosmocPushButton *exportButton;
};

#endif // MESHPANEL_H

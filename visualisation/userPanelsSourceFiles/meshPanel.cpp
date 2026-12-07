#include "..\\userPanelsHeaderFiles\\meshPanel.h"
#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"

#include <QGridLayout>
#include <QLabel>
#include <QGroupBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QVBoxLayout>

MeshPanel::MeshPanel(QWidget *parent): QWidget(parent){
    setupUI();
}

void MeshPanel::setupUI(){

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    setLayout(mainLayout);

    QGroupBox *box = new QGroupBox("Сетка", this);
    grid = new QGridLayout(box);
    grid->setAlignment(Qt::AlignTop);
    box->setLayout(grid);
    mainLayout->addWidget(box);

    QLabel *title = new QLabel("Прямоугольная (декартова) сетка, МКР");
    title->setFont(QFont("Segoe UI", 10));
    grid->addWidget(title, 0, 0, 1, 2);

    xminSpin = new QDoubleSpinBox(box);
    xminSpin->setRange(-1e6, 1e6); xminSpin->setValue(0.0);
    xmaxSpin = new QDoubleSpinBox(box);
    xmaxSpin->setRange(-1e6, 1e6); xmaxSpin->setValue(1.0);
    yminSpin = new QDoubleSpinBox(box);
    yminSpin->setRange(-1e6, 1e6); yminSpin->setValue(0.0);
    ymaxSpin = new QDoubleSpinBox(box);
    ymaxSpin->setRange(-1e6, 1e6); ymaxSpin->setValue(1.0);

    nxSpin = new QSpinBox(box);
    nxSpin->setRange(2, 2000); nxSpin->setValue(21);
    nySpin = new QSpinBox(box);
    nySpin->setRange(2, 2000); nySpin->setValue(21);

    grid->addWidget(new QLabel("x min (м):", box),        1, 0);
    grid->addWidget(xminSpin,                             1, 1);
    grid->addWidget(new QLabel("x max (м):", box),        2, 0);
    grid->addWidget(xmaxSpin,                             2, 1);
    grid->addWidget(new QLabel("y min (м):", box),        3, 0);
    grid->addWidget(yminSpin,                             3, 1);
    grid->addWidget(new QLabel("y max (м):", box),        4, 0);
    grid->addWidget(ymaxSpin,                             4, 1);
    grid->addWidget(new QLabel("Узлов по x:", box),       5, 0);
    grid->addWidget(nxSpin,                               5, 1);
    grid->addWidget(new QLabel("Узлов по y:", box),       6, 0);
    grid->addWidget(nySpin,                               6, 1);

    showNodesCheck = new QCheckBox("Показывать узлы", box);
    showNodesCheck->setChecked(true);
    showCellsCheck = new QCheckBox("Показывать ячейки", box);
    showCellsCheck->setChecked(false);
    grid->addWidget(showNodesCheck, 7, 0, 1, 2);
    grid->addWidget(showCellsCheck, 8, 0, 1, 2);

    buildButton = new LosmocPushButton("Построить сетку", box);
    removeButton = new LosmocPushButton("Удалить сетку", box);
    exportButton = new LosmocPushButton("Экспорт сетки (CSV)", box);
    grid->addWidget(buildButton, 9, 0, 1, 2);
    grid->addWidget(removeButton, 10, 0, 1, 2);
    grid->addWidget(exportButton, 11, 0, 1, 2);

    connect(buildButton, &QPushButton::clicked, this, [this]() {
        emit buildMeshRequested(currentParams());
    });
    connect(removeButton, &QPushButton::clicked, this, &MeshPanel::removeMeshRequested);
    connect(exportButton, &QPushButton::clicked, this, [this]() {
        emit exportMeshRequested(currentParams());
    });
}

MeshParams MeshPanel::currentParams() const{
    MeshParams p;
    p.xmin = xminSpin->value();
    p.xmax = xmaxSpin->value();
    p.ymin = yminSpin->value();
    p.ymax = ymaxSpin->value();
    p.nx = nxSpin->value();
    p.ny = nySpin->value();
    return p;
}

void MeshPanel::setDomainBounds(double xmin, double xmax, double ymin, double ymax){
    xminSpin->setValue(xmin);
    xmaxSpin->setValue(xmax);
    yminSpin->setValue(ymin);
    ymaxSpin->setValue(ymax);
}

bool MeshPanel::isShowNodes() const{ return showNodesCheck->isChecked(); }
bool MeshPanel::isShowCells() const{ return showCellsCheck->isChecked(); }

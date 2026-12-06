#ifndef LEFTTOOLBAR_H
#define LEFTTOOLBAR_H

#include <QActionGroup>
#include <QAction>
#include <QToolBar>

class LeftToolBar: public QToolBar{
    Q_OBJECT
public:
    explicit LeftToolBar(QWidget *parent = nullptr);

public slots:
    void onGeometryToolBarActionClicked();
    void onMaterialToolBarActionClicked();
    void onPhysicsToolBarActionClicked();
    void onMeshToolBarActionClicked();
    void onStudyToolBarActionClicked();
    void onResultsToolBarActionClicked();

signals:
    void geometryToolBarActionTriggered();
    void materialToolBarActionTriggered();
    void physicsToolBarActionTriggered();
    void meshToolBarActionTriggered();
    void studyToolBarActionTriggered();
    void resultsToolBarActionTriggered();
private:

    QAction *geometryAction;
    QAction *materialAction;
    QAction *physicsAction;
    QAction *meshAction;
    QAction *studyAction;
    QAction *resultsAction;

    QPixmap *geometryIcon = new QPixmap("icons/geometry.png");
    QPixmap *materialIcon = new QPixmap("icons/material.png");
    QPixmap *physicsIcon = new QPixmap("icons/physics.png");
    QPixmap *meshIcon = new QPixmap("icons/mesh.png");
    QPixmap *studyIcon = new QPixmap("icons/study.png");
    QPixmap *resultsIcon = new QPixmap("icons/results.png");

    void setupUI();

};

#endif // LEFTTOOLBAR_H

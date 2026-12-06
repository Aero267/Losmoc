#include "..\\userPanelsHeaderFiles\\leftToolBar.h"

LeftToolBar::LeftToolBar(QWidget *parent): QToolBar(parent){
    setupUI();
}

void LeftToolBar::setupUI(){

    this->setIconSize(QSize(50,50));
    this->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);

    QActionGroup *modelSectionActionsGroup = new QActionGroup(this);

    geometryAction = new QAction(QIcon(*geometryIcon), "Геометрия");
    geometryAction->setCheckable(true);//нужно, чтобы при нажатии кнопка оставалась нажатой
    materialAction = new QAction(QIcon(*materialIcon), "Материал");
    materialAction->setCheckable(true);
    physicsAction = new QAction(QIcon(*physicsIcon), "Физика");
    physicsAction->setCheckable(true);
    meshAction = new QAction(QIcon(*meshIcon), "Сетка");
    meshAction->setCheckable(true);
    studyAction = new QAction(QIcon(*studyIcon), "Исследование");
    studyAction->setCheckable(true);
    resultsAction = new QAction(QIcon(*resultsIcon), "Результаты");
    resultsAction->setCheckable(true);

    modelSectionActionsGroup->addAction(geometryAction);
    modelSectionActionsGroup->addAction(materialAction);
    modelSectionActionsGroup->addAction(physicsAction);
    modelSectionActionsGroup->addAction(meshAction);
    modelSectionActionsGroup->addAction(studyAction);
    modelSectionActionsGroup->addAction(resultsAction);

    this->addAction(geometryAction);
    this->addAction(materialAction);
    this->addAction(physicsAction);
    this->addAction(meshAction);
    this->addAction(studyAction);
    this->addAction(resultsAction);

    connect(geometryAction, &QAction::triggered, this, &LeftToolBar::onGeometryToolBarActionClicked);
    connect(materialAction, &QAction::triggered, this, &LeftToolBar::onMaterialToolBarActionClicked);
    connect(physicsAction, &QAction::triggered, this, &LeftToolBar::onPhysicsToolBarActionClicked);
    connect(meshAction, &QAction::triggered, this, &LeftToolBar::onMeshToolBarActionClicked);
    connect(studyAction, &QAction::triggered, this, &LeftToolBar::onStudyToolBarActionClicked);
    connect(resultsAction, &QAction::triggered, this, &LeftToolBar::onResultsToolBarActionClicked);
}

void LeftToolBar::onGeometryToolBarActionClicked(){
    emit geometryToolBarActionTriggered();
}
void LeftToolBar::onMaterialToolBarActionClicked(){
    emit materialToolBarActionTriggered();
}
void LeftToolBar::onPhysicsToolBarActionClicked(){
    emit physicsToolBarActionTriggered();
}
void LeftToolBar::onMeshToolBarActionClicked(){
    emit meshToolBarActionTriggered();
}
void LeftToolBar::onStudyToolBarActionClicked(){
    emit studyToolBarActionTriggered();
}
void LeftToolBar::onResultsToolBarActionClicked(){
    emit resultsToolBarActionTriggered();
}
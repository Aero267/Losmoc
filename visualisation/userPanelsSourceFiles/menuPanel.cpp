#include "..\\userPanelsHeaderFiles\\menuPanel.h"

MenuPanel::MenuPanel(QWidget *parent):QMenuBar(parent){
    setupUI();
}

void MenuPanel::setupUI(){

    fileMenu = this->addMenu("&File");
    quitAction = new QAction(*closeIcon, "Quit", this);
    quitAction->setShortcuts(QKeySequence::Quit);
    newAction = new QAction(*newIcon, "&New", this);
    newAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_P));
    openAction = new QAction(*openIcon, "&Open", this);
    openAction->setShortcut(QKeySequence(Qt::CTRL + Qt::Key_O));
    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addSeparator();
    fileMenu->addAction(quitAction);
    helpMenu = this->addMenu("Help");
    aboutAction = new QAction("About", this);
    aboutAction->setShortcut(QKeySequence(Qt::CTRL+Qt::Key_H));
    helpMenu->addAction(aboutAction);

    connect(quitAction, &QAction::triggered, this, &MenuPanel::onQuitActionClicked);
}

void MenuPanel::onQuitActionClicked(){
        emit quitActionTriggered();
}
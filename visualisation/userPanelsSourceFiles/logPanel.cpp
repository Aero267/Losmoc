#include "..\\userPanelsHeaderFiles\\logPanel.h"

#include <QGridLayout>
#include <QButtonGroup>

LogPanel::LogPanel(QWidget *parent): QWidget(parent){
    setupUI();
}

void LogPanel::setupUI(){

    QGridLayout *logRightWindowGridLayout = new QGridLayout(this);
    logRightWindowGridLayout->setContentsMargins(0,0,0,0);
    logRightWindowGridLayout->setSpacing(0);
    this->setLayout(logRightWindowGridLayout);

    QButtonGroup *logButtonGroupRightWindow = new QButtonGroup(this);
    messagesButtonRightWindow = new LosmocPushButton("Сообщения", this);
    messagesButtonRightWindow->setCheckable(true);
    logButtonRightWindow = new LosmocPushButton("Лог", this);
    logButtonRightWindow->setCheckable(true);

    logButtonGroupRightWindow->addButton(messagesButtonRightWindow);
    logButtonGroupRightWindow->addButton(logButtonRightWindow);

    logTextEditRightWindow = new QTextEdit(this);
    logTextEditRightWindow->setReadOnly(true);

    logRightWindowGridLayout->addWidget(messagesButtonRightWindow, 0, 0);
    logRightWindowGridLayout->addWidget(logButtonRightWindow, 0, 1);
    logRightWindowGridLayout->addWidget(logTextEditRightWindow, 1, 0, 1, 8);
}
void LogPanel::appendLog(const QString &message)
{
    logTextEditRightWindow->append(message);
}

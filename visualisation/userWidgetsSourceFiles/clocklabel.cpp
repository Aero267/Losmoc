#include "..\\userWidgetsHeaderFiles\\clocklabel.h"

#include <QTimer>
#include <QTime>

ClockLabel::ClockLabel(QWidget *parent): QLabel(parent){
    QTimer *timer = new QTimer(this);
    timer->setInterval(1000);
    connect(timer, SIGNAL(timeout()), this, SLOT(updateTime()));
    timer->start();
    updateTime();//Чтобы label был сразу изменён и польз не увидел его изначальную инициализацию
}

void ClockLabel::updateTime(){
    setText(QTime::currentTime().toString("hh:mm:ss"));
}
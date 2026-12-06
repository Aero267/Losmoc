#include "..\\userWidgetsHeaderFiles\\eventWidget.h"

void EventWidget::closeEvent(QCloseEvent *event){
    emit gotEvent(tr("closeEvent"));
}
void EventWidget::enterEvent(QEvent *event){
    emit gotEvent(tr("enterEvent"));
}
void EventWidget::leaveEvent(QEvent *event){
    emit gotEvent(tr("leaveEvent"));
}
void EventWidget::showEvent(QShowEvent *event){
    emit gotEvent(tr("showEvent"));
}
void EventWidget::hideEvent(QHideEvent *event){
    emit gotEvent(tr("hideEvent"));
}
void EventWidget::paintEvent(QPaintEvent *event){
    //emit gotEvent(tr("paintEvent"));
}

void EventWidget::keyPressEvent(QKeyEvent *event){

    emit gotEvent(QString("keyPressEvent(text:%1, modifiers:%2)")
        .arg(event->text())
        .arg(event->modifiers()==0?tr("NoModifier"):(
        (event->modifiers() & Qt::ShiftModifier ==0? tr(""):
        tr("ShiftModifier"))+
        (event->modifiers() & Qt::ControlModifier == 0? tr(""):
        tr("ControlModifier"))+
        (event->modifiers() & Qt::AltModifier == 0? tr(""):
        tr("AltModifier"))+
        (event->modifiers() & Qt::MetaModifier == 0? tr(""):
        tr("MetaModifier"))+
        (event->modifiers() & Qt::KeypadModifier == 0? tr(""):
        tr("KeypadModifier"))+
        (event->modifiers() & Qt::GroupSwitchModifier == 0? tr(""):
        tr("GroupSwitchModifier")))));
}

void EventWidget::keyReleaseEvent(QKeyEvent *event){

    emit gotEvent(QString("keyReleaseEvent(text:%1")
                      .arg(event->text()));
}

void EventWidget::contextMenuEvent(QContextMenuEvent *event){

    emit gotEvent(QString("contextMenuEvent(x:%1, y%2, reason:%3)")
                    .arg(event->x())
                    .arg(event->y())
                    .arg(event->reason() == QContextMenuEvent::Other? "Other":
                    (event->reason() == QContextMenuEvent::Keyboard? "Keyboard":
                    "Mouse")));
}

void EventWidget::mouseDoubleClickEvent(QMouseEvent *event){
    emit gotEvent(QString("mouseDoubleClickEvent(x:%1, y:%2, button:%3)")
                    .arg(event->x())
                    .arg(event->y())
                    .arg(event->button()==Qt::LeftButton? "LeftButton":
                    event->button() == Qt::RightButton? "RightButton":
                    event->button()==Qt::MiddleButton? "MiddleButton":
                    event->button()==Qt::XButton1? "XButton1":
                    "XButton2"));
}

void EventWidget::mouseMoveEvent(QMouseEvent *event){

    emit gotEvent(tr("mouseMoveEvent"));
}
void EventWidget::mousePressEvent(QMouseEvent *event){

    emit gotEvent(QString("mousePressEvent(x:%1, y;%2)")
                      .arg(event->x()).arg(event->y()));
}

void EventWidget::mouseReleaseEvent(QMouseEvent *event){
    emit gotEvent(QString("mouseReleaseEvent(x:%1, y:%2)")
                  .arg(event->x()).arg(event->y()));
}

void EventWidget::wheelEvent(QWheelEvent *event){
    emit gotEvent(QString("wheelEvent)"));
}

EventWidget::EventWidget(QWidget *parent):QWidget(parent){}




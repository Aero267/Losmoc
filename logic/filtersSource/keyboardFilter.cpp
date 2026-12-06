#include "..\\filtersHeader\\keyboardFilter.h"

KeyboardFilter::KeyboardFilter(QObject *parent): QObject(parent){}

bool KeyboardFilter::eventFilter(QObject *dist, QEvent *event){

    if(event->type() == QEvent::KeyPress){
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        static QString digits = QString("1234567890.");
        if(digits.indexOf(keyEvent->text()) != -1) return false;
        else return true;
    }
    return QObject::eventFilter(dist, event);
}
//static у QString нужен для указания, что digits будет создана
//только 1 раз во время выполнения программы, а не при каждом вызове функции
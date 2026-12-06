#ifndef KEYBOARDFILTER_H
#define KEYBOARDFILTER_H

#include <QEvent>
#include <QKeyEvent>

class KeyboardFilter: public QObject{

public:
    KeyboardFilter(QObject *parent = 0);
protected:
    bool eventFilter(QObject *dist, QEvent *event);
};

#endif // KEYBOARDFILTER_H

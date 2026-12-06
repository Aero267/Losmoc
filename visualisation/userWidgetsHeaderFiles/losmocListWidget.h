#ifndef LOSMOCLISTWIDGET_H
#define LOSMOCLISTWIDGET_H

#include<QListWidget>

class LosmocListWidget: public QListWidget{
    Q_OBJECT
public:
    LosmocListWidget(QWidget *parent = nullptr);
};

#endif // LOSMOCLISTWIDGET_H

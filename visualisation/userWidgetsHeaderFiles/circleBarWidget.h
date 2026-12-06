#ifndef CIRCLEBARWIDGET_H
#define CIRCLEBARWIDGET_H

#include <QPaintEvent>
#include <QSize>
#include <QWheelEvent>
#include <QWidget>

class CircleBar: public QWidget{

    Q_OBJECT
public:
    CircleBar(int value = 10, QWidget *parent = 0);
    int value() const;//const - не могу изменить ни одно не статическое
    int heightForWidth(int) const;//поле внутри метода
    QSize sizeHint() const;
public slots:
    void setValue(int);
signals:
    void valueChanged(int);
protected:
    void paintEvent(QPaintEvent *event);
    void wheelEvent(QWheelEvent *event);
private:
    int m_value;
};

#endif // CIRCLEBARWIDGET_H

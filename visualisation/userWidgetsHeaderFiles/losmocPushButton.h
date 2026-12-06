#ifndef LOSMOCPUSHBUTTON_H
#define LOSMOCPUSHBUTTON_H

#include <QPushButton>

class LosmocPushButton: public QPushButton{
    Q_OBJECT
public:
    LosmocPushButton(QWidget *parent = nullptr);
    LosmocPushButton(const QString label, QWidget *parent = nullptr);
};

#endif // LOSMOCPUSHBUTTON_H

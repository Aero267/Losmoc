#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"

LosmocPushButton::LosmocPushButton(QWidget *parent):QPushButton(parent){
    // Стили теперь задаются глобально в style.qss
}

LosmocPushButton::LosmocPushButton(const QString label, QWidget *parent):QPushButton(label, parent){
    // Стили теперь задаются глобально в style.qss
}
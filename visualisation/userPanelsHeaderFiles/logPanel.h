#ifndef LOGPANEL_H
#define LOGPANEL_H

#include "..\\userWidgetsHeaderFiles\\losmocPushButton.h"
#include <QTextEdit>

class LogPanel: public QWidget{
    Q_OBJECT
public:
    explicit LogPanel(QWidget *parent = nullptr);
private:

    LosmocPushButton *messagesButtonRightWindow;
    LosmocPushButton *logButtonRightWindow;
    QTextEdit *logTextEditRightWindow;

    void setupUI();
};

#endif // LOGPANEL_H
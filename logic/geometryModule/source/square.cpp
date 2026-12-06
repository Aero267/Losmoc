#include "..\\header\\square.h"

Square::Square(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    sideLength = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

QString Square::getClassType(){return QString("Квадрат");}

void Square::setType(QString t){type = t;}
void Square::setSideLength(double sl){sideLength = sl;}
void Square::setCenter(QString c){center = c;}
void Square::setX(double nx){x = nx;}
void Square::setY(double ny){y = ny;}
void Square::setRotation(double r){rotation = r;}

QString Square::getType(){return type;}
double Square::getSideLength(){return sideLength;}
QString Square::getCenter(){return center;}
double Square::getX(){return x;}
double Square::getY(){return y;}
double Square::getRotation(){return rotation;}


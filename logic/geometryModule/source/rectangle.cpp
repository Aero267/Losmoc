#include "..\\header\\rectangle.h"

Rectangle::Rectangle(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    width = 0;
    height = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

QString Rectangle::getClassType(){return QString("Прямоугольник");}

void Rectangle::setType(QString t){type = t;}
void Rectangle::setWidth(double w){width = w;}
void Rectangle::setHeight(double h){height = h;}
void Rectangle::setCenter(QString c){center = c;}
void Rectangle::setX(double nx){x = nx;}
void Rectangle::setY(double ny){y = ny;}
void Rectangle::setRotation(double r){rotation = r;}

QString Rectangle::getType(){return type;}
double Rectangle::getWidth(){return width;}
double Rectangle::getHeight(){return height;}
QString Rectangle::getCenter(){return center;}
double Rectangle::getX(){return x;}
double Rectangle::getY(){return y;}
double Rectangle::getRotation(){return rotation;}


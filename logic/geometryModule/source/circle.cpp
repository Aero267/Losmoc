#include "..\\header\\circle.h"

Circle::Circle(QString name, QObject *parent): Primitive(name, parent){
    type = "Заполненный";
    radius = 0;
    sectorAngle = 0;
    center = "В центре";
    x = 0;
    y = 0;
    rotation = 0;
}

QString Circle::getClassType(){return QString("Круг");}

void Circle::setType(QString t){type = t;}
void Circle::setRadius(double r){radius = r;}
void Circle::setSectorAngle(double sa){sectorAngle = sa;}
void Circle::setCenter(QString c){center = c;}
void Circle::setX(double nx){x = nx;}
void Circle::setY(double ny){y = ny;}
void Circle::setRotation(double r){rotation = r;}

QString Circle::getType(){return type;}
double Circle::getRadius(){return radius;}
double Circle::getSectorAngle(){return sectorAngle;}
QString Circle::getCenter(){return center;}
double Circle::getX(){return x;}
double Circle::getY(){return y;}
double Circle::getRotation(){return rotation;}


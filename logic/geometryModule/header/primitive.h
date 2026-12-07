#ifndef PRIMITIVE_H
#define PRIMITIVE_H

#include <QObject>
#include <QString>

class Primitive: public QObject{

    Q_OBJECT
public:
    // Роль примитива при построении сетки (аналог COMSOL: Geometry Object)
    enum class Role {
        Domain,       // расчётная область (прямоугольник/квадрат) — задаёт границы области
        Body,         // тело-препятствие (круг и т.п.) — вырезается из сетки
        BoundaryLine  // линия/граница (пока только рисуется)
    };
    Q_ENUM(Role)

    explicit Primitive(const QString &name, QObject *parent = nullptr): QObject(parent), label(name){}
    virtual ~Primitive() = default;

    virtual QString getClassType(){return QString("");}

    // Является ли примитив телом, вырезаемым из сетки (уровень 2)
    virtual bool isCuttingBody() const { return role == Role::Body; }

    void setLabel(QString l){label=l;}
    QString getLabel(){return label;}

    void setRole(Role r){role=r;}
    Role getRole() const {return role;}

    void setRoleFromString(const QString &r);
    QString roleToString() const;

protected:
    QString label;
    Role role = Role::Body;   // по умолчанию — тело (безопасно для решателя)
};

#endif // PRIMITIVE_H

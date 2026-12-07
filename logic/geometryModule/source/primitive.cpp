#include "..\\header\\primitive.h"

void Primitive::setRoleFromString(const QString &r)
{
    if (r == "Область расчёта")     role = Role::Domain;
    else if (r == "Линия/граница")  role = Role::BoundaryLine;
    else                            role = Role::Body;
}

QString Primitive::roleToString() const
{
    switch (role) {
    case Role::Domain:       return QStringLiteral("Область расчёта");
    case Role::BoundaryLine: return QStringLiteral("Линия/граница");
    case Role::Body:         return QStringLiteral("Тело");
    }
    return QStringLiteral("Тело");
}

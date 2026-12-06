#ifndef GRAPHICPANEL_H
#define GRAPHICPANEL_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QList>
#include <QResizeEvent>
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"

class Square;
class Rectangle;
class Circle;
class Line;

class GraphicPanel : public QWidget {
    Q_OBJECT
public:
    explicit GraphicPanel(QWidget *parent = nullptr);

public slots:
    void buildAll(const QList<Primitive*> &primitives);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUI();
    void buildSquare(Square *square);
    void buildRectangle(Rectangle *rectangle);
    void buildCircle(Circle *circle);
    void buildLine(Line *line);
    void fitViewToItems();

    QGraphicsScene *scene;
    QGraphicsView  *view;
};

#endif // GRAPHICPANEL_H
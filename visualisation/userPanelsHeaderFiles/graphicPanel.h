#ifndef GRAPHICPANEL_H
#define GRAPHICPANEL_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QList>
#include <QResizeEvent>
#include "..\\..\\logic\\geometryModule\\header\\primitive.h"
#include "..\\..\\logic\\meshModule\\header\\MeshData.h"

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
    // Показ/обновление сетки поверх геометрии. Пустой MeshData скрывает сетку.
    void showMesh(const MeshData &mesh, bool showNodes = true, bool showCells = false);
    void clearMesh();

signals:
    // Сетка изменилась — MainWindow должен пересобрать сцену (buildAll),
    // который нарисует mesh-слой поверх геометрии.
    void meshDisplayRequested();

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    void setupUI();
    void buildSquare(Square *square);
    void buildRectangle(Rectangle *rectangle);
    void buildCircle(Circle *circle);
    void buildLine(Line *line);
    void fitViewToItems();
    void drawMeshItems(const MeshData &mesh, bool showNodes, bool showCells);

    QGraphicsScene *scene;
    QGraphicsView  *view;

    // Сетка хранится отдельно от геометрии: при пересборке примитивов
    // (buildAll) mesh-слой сохраняется и перерисовывается поверх.
    MeshData currentMesh;
    bool meshVisible = false;
    bool meshShowNodes = true;
    bool meshShowCells = false;
};

#endif // GRAPHICPANEL_H
#ifndef MESHPARAMS_H
#define MESHPARAMS_H

// Параметры построения равномерной прямоугольной (декартовой) сетки.
// Метод конечных разностей: узлы располагаются в узлах
// x_i = xmin + i*hx, y_j = ymin + j*hy, i=0..Nx-1, j=0..Ny-1.
struct MeshParams
{
    // Границы расчётной области (метры)
    double xmin = 0.0;
    double xmax = 1.0;
    double ymin = 0.0;
    double ymax = 1.0;

    // Число узлов по каждому направлению (включая границы)
    int nx = 21;
    int ny = 21;

    bool isValid() const
    {
        return (xmax > xmin) && (ymax > ymin) && (nx >= 2) && (ny >= 2);
    }

    double hx() const { return (xmax - xmin) / double(nx - 1); }
    double hy() const { return (ymax - ymin) / double(ny - 1); }
};

#endif // MESHPARAMS_H

#ifndef POINT_H_
#define POINT_H_

#include <cmath>

// Структура для представления точки на 2D плоскости.
struct Point {
  double x;
  double y;

  Point() : x(0.0), y(0.0) {}
  Point(double x_val, double y_val) : x(x_val), y(y_val) {}
};

// Функция вычисления Евклидова расстояния между двумя точками.
inline double GetDistance(const Point& a, const Point& b) {
  double dx = a.x - b.x;
  double dy = a.y - b.y;
  return std::sqrt(dx * dx + dy * dy);
}

#endif  
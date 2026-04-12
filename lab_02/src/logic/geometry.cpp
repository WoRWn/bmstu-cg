#include "geometry.h"
#include <QtMath>

#define EPS 1e-6

void PointShift(QPointF &point, const QPointF &shift)
{
    point += shift;
}

void PointRotate(QPointF &point, const QPointF &center, const double degrees_angle)
{
    QPointF to_origin = { -center.x(), -center.y() };
    PointShift(point, to_origin);

    double radians_angle = qDegreesToRadians(degrees_angle);
    double cosa = qCos(radians_angle);
    double sina = qSin(radians_angle);
    double x = point.x();
    double y = point.y();

    point.setX(x * cosa - y * sina);
    point.setY(x * sina + y * cosa);

    QPointF from_origin = { center.x(), center.y() };
    PointShift(point, from_origin);
}

void PointScale(QPointF &point, const QPointF &center, const double scale)
{
    QPointF to_origin = { -center.x(), -center.y() };
    PointShift(point, to_origin);

    double x = point.x();
    double y = point.y();

    point.setX(x * scale);
    point.setY(y * scale);

    QPointF from_origin = { center.x(), center.y() };
    PointShift(point, from_origin);
}

void PointReflectByPoint(QPointF &point, const QPointF &center)
{
    QPointF to_origin = { -center.x(), -center.y() };
    PointShift(point, to_origin);

    double x = point.x();
    double y = point.y();

    point.setX(-x);
    point.setY(-y);

    QPointF from_origin = { center.x(), center.y() };
    PointShift(point, from_origin);
}

void PointReflectByLine(QPointF &point, const QLineF &line)
{
    double dx = line.x1() - line.x2();
    double dy = line.y1() - line.y2();

    double proj_x;
    double proj_y;
    double square_length = dx * dx + dy * dy;
    if (square_length < EPS)
    {
        proj_x = line.x1();
        proj_y = line.y1();
    }
    else
    {
        double t = ((point.x() - line.x1()) * dx + (point.y() - line.y1()) * dy) / square_length;
        proj_x = line.x1() + t * dx;
        proj_y = line.y1() + t * dy;
    }
    point.setX(2 * proj_x - point.x());
    point.setY(2 * proj_y - point.y());
}

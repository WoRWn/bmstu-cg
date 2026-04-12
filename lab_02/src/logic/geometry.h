#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <QPointF>
#include <QLineF>

void PointShift(QPointF &point, const QPointF &shift);
void PointRotate(QPointF &point, const QPointF &center, const double degrees_angle);
void PointScale(QPointF &point, const QPointF &center, const double scale);
void PointReflectByPoint(QPointF &point, const QPointF &center);
void PointReflectByLine(QPointF &point, const QLineF &line);

#endif

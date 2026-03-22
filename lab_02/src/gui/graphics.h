#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <QGraphicsScene>
#include <QPointF>

typedef struct
{
  QPointF O;
  QPointF X;
  QPointF Y;
} CoordSystem;

void DrawFreddy(QGraphicsScene *scene, const CoordSystem &coord_system);

#endif
#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <QGraphicsScene>

#include "geometry.h"

void DrawOrdinaryPoint(QGraphicsScene *scene, const QPointF &point, size_t ind);
void DrawCircle(QGraphicsScene *scene, QPointF center, QPointF point);
void DrawResult(QGraphicsScene *scene, vector<QPointF> res_points);
void RedrawPoints(QGraphicsScene *scene, vector<QPointF> points);
void ScaleScene(QGraphicsScene *scene, QGraphicsView *view, vector<QPointF> points);

#endif // GRAPHICS_H

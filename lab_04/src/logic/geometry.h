#pragma once
#include <QPainter>
#include <QPoint>

void DrawEllipseCanonical(QPainter &painter, const QPoint &center, int a, int b);
void DrawEllipseParametric(QPainter &painter, const QPoint &center, int a, int b, int points);

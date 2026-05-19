#pragma once
#include <vector>
#include <QImage>
#include <QColor>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

using Polygon = std::vector<QPoint>;

void FillPolygonScanline(
    QImage &image,
    const std::vector<Polygon> &polygons,
    QColor fillColor,
    bool withDelay,
    QGraphicsScene *scene,
    QGraphicsPixmapItem *&canvasItem
);

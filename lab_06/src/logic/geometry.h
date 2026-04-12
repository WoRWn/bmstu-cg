#pragma once
#include <QImage>
#include <QColor>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QPoint>

void SeedFillScanline(
    QImage &image,
    QPoint seed,
    QColor fillColor,
    QColor boundaryColor,
    bool withDelay,
    QGraphicsScene *scene,
    QGraphicsPixmapItem *&canvasItem
);

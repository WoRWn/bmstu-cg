#include "geometry.h"
#include <algorithm>
#include <cmath>
#include <QThread>
#include <QApplication>
#include <QPixmap>

static void processEdge(const QPoint &p1, const QPoint &p2, int y, std::vector<int> &intersections);

void FillPolygonScanline(QImage &image, const std::vector<Polygon> &polygons, QColor fillColor, bool withDelay, QGraphicsScene *scene, QGraphicsPixmapItem *&canvasItem)
{
    int width = image.width();
    int height = image.height();

    for (int y = 0; y < height; y++)
    {
        std::vector<int> intersections;

        for (const auto &poly : polygons)
        {
            for (size_t i = 0; i < poly.size(); i++)
            {
                processEdge(poly[i], poly[(i + 1) % poly.size()], y, intersections);
            }
        }

        if (intersections.empty())
            continue;

        std::sort(intersections.begin(), intersections.end());

        bool inside = false;
        int idx = 0;

        for (int x = 0; x < width; x++)
        {
            while (idx < intersections.size() && x == intersections[idx])
            {
                inside = !inside;
                idx++;
            }

            if (inside)
                image.setPixelColor(x, y, fillColor);
        }

        if (withDelay)
        {
            QPixmap pixmap = QPixmap::fromImage(image);
            if (canvasItem)
                canvasItem->setPixmap(pixmap);
            else
                canvasItem = scene->addPixmap(pixmap);
            QApplication::processEvents();
            QThread::msleep(2);
        }
    }
}

static void processEdge(const QPoint &p1, const QPoint &p2, int y, std::vector<int> &intersections)
{
    if (p1.y() == p2.y())
        return;

    int y_min = std::min(p1.y(), p2.y());
    int y_max = std::max(p1.y(), p2.y());

    if (y < y_min || y >= y_max)
        return;

    double x = p1.x() + (double)(y - p1.y()) * (p2.x() - p1.x()) / (p2.y() - p1.y());

    int xi = (int)std::ceil(x - 0.5);

    intersections.push_back(xi);
}

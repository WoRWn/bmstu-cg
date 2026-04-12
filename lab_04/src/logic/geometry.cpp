#include "geometry.h"
#include <cmath>

void DrawEllipseCanonical(QPainter &painter, const QPoint &center, int a, int b)
{
    int cx = center.x();
    int cy = center.y();
    double a_sq = a * a;
    double b_sq = b * b;

    for (int x = -a; x <= a; x++) 
    {
        int y = std::round(std::sqrt(b_sq * (1 - (x * x) / a_sq)));
        painter.drawPoint(cx + x, cy + y); 
        painter.drawPoint(cx + x, cy - y); 
    }

    for (int y = -b; y <= b; y++) 
    {
        int x = std::round(std::sqrt(a_sq * (1 - (y * y) / b_sq)));
        painter.drawPoint(cx + x, cy + y); 
        painter.drawPoint(cx - x, cy + y);
    }
}

void DrawEllipseParametric(QPainter &painter, const QPoint &center, int a, int b, int points_cnt)
{
    int cx = center.x();
    int cy = center.y();

    for (int i = 0; i < points_cnt; i++) 
    {
        double t = 2 * M_PI * i / points_cnt;
        int x = cx + a * cos(t);
        int y = cy + b * sin(t);
        painter.drawPoint(x, y);
    }
}

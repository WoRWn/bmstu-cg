#include "geometry.h"
#include <cmath>
#include <QColor>

#define I 255

static void DrawPixel(QPainter &painter, int x, int y);
static void DrawPixel(QPainter &painter, int x, int y, double intensity);
static int sign(int val);

DrawLineData DrawLineStandart(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    painter.drawLine(p_a, p_b);
    return { 0, 0 };
}

DrawLineData DrawLineDigitalDifferentialAnalyzer(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    int x1 = p_a.x();
    int y1 = p_a.y();
    int x2 = p_b.x();
    int y2 = p_b.y();

    if (x1 == x2 && y1 == y2)
        return { 0, 0 };

    int L = std::max(abs(x2 - x1), abs(y2 - y1));

    double dx = (double)(x2 - x1) / L;
    double dy = (double)(y2 - y1) / L;

    double x = x1;
    double y = y1;

    int pixels_cnt = 0;

    for (size_t i = 0; i <= L; ++i)
    {
        int r_x = std::round(x);
        int r_y = std::round(y);
        DrawPixel(painter, r_x, r_y);
        pixels_cnt++;
    
        x += dx;
        y += dy;
    }
    return {pixels_cnt, std::min(abs(x2 - x1), abs(y2 - y1))};
}

DrawLineData DrawLineBresenhamInt(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    int x = p_a.x();
    int y = p_a.y();

    int dx = p_b.x() - p_a.x();
    int dy = p_b.y() - p_a.y();

    int sx = sign(dx);
    int sy = sign(dy);

    dx = abs(dx);
    dy = abs(dy);

    bool swap = false;
    if (dy > dx)
    {
        swap = true;
        std::swap(dx, dy);
    }

    int e = 2 * dy - dx;
    int pixels_cnt = 0;
    int steps_cnt = 0;

    for (size_t i = 0; i <= dx; ++i)
    {
        DrawPixel(painter, x, y);
        pixels_cnt++;

        if (e >= 0)
        {
            if (!swap)
                y += sy;
            else
                x += sx;
            e -= 2 * dx;
            steps_cnt++;
        }

        if (!swap)
            x += sx;
        else
            y += sy;
        e += 2 * dy;
    }
    return {pixels_cnt, steps_cnt};
}

DrawLineData DrawLineBresenhamFloat(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    int x = p_a.x();
    int y = p_a.y();

    int dx = p_b.x() - p_a.x();
    int dy = p_b.y() - p_a.y();

    int sx = sign(dx);
    int sy = sign(dy);

    dx = abs(dx);
    dy = abs(dy);

    bool swap = false;
    if (dy > dx)
    {
        swap = true;
        std::swap(dx, dy);
    }

    double m = (double)(dy) / dx;
    double e = m - 0.5;
    int pixels_cnt = 0;
    int steps_cnt = 0;
    for (size_t i = 0; i <= dx; ++i)
    {
        DrawPixel(painter, x, y);
        pixels_cnt++;

        if (e >= 0)
        {
            if (!swap)
                y += sy;
            else
                x += sx;
            e -= 1.0;
            steps_cnt++;
        }

        if (!swap)
            x += sx;
        else
            y += sy;
        e += m;
    }
    return {pixels_cnt, steps_cnt};
}

DrawLineData DrawLineBresenhamAntialiasing(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    int x1 = p_a.x();
    int y1 = p_a.y();
    int x2 = p_b.x();
    int y2 = p_b.y();

    int dx = x2 - x1;
    int dy = y2 - y1;

    int sx = sign(dx);
    int sy = sign(dy);

    dx = abs(dx);
    dy = abs(dy);

    bool swap = false;

    if (dy > dx)
    {
        std::swap(dx, dy);
        swap = true;
    }

    double m = I * ((double)dy / dx);
    int w = I - m;
    int e = I / 2;

    int x = x1;
    int y = y1;

    DrawPixel(painter, x, y, m / 2);
    int pixels_cnt = 1;
    int steps_cnt = 0;
    for (size_t i = 0; i < dx; i++)
    {
        if (e < w)
        {
            if (!swap)
                x += sx;
            else
                y += sy;
            e += m;
        }
        else
        {
            x += sx;
            y += sy;
            e -= w;
            steps_cnt++;
        }
        DrawPixel(painter, x, y, e);
        pixels_cnt++;
    }
    return {pixels_cnt, steps_cnt};
}  

DrawLineData DrawLineWu(QPainter &painter, const QPoint &p_a, const QPoint &p_b)
{
    int x1 = p_a.x();
    int y1 = p_a.y();
    int x2 = p_b.x();
    int y2 = p_b.y();

    int dx = x2 - x1;
    int dy = y2 - y1;

    bool steep = abs(dy) > abs(dx);

    if (steep)
    {
        std::swap(x1, y1);
        std::swap(x2, y2);
    }

    if (x1 > x2)
    {
        std::swap(x1, x2);
        std::swap(y1, y2);
    }

    dx = x2 - x1;
    dy = y2 - y1;

    double m = (dx == 0) ? 0 : (double)dy / dx;
    double y = y1 + 0.5;

    int pixels_cnt = 0;
    int steps_cnt = 0;

    for (int x = x1; x <= x2; x++)
    {
        int floor_y = floor(y);

        double d1 = y - floor_y;
        double d2 = 1 - d1;

        if (!steep)
        {
            DrawPixel(painter, x, floor_y, d2 * I);
            DrawPixel(painter, x, floor_y + 1, d1 * I);
        }
        else 
        {
            DrawPixel(painter, floor_y, x, d2 * I);
            DrawPixel(painter, floor_y + 1, x, d1 * I);
        }

        pixels_cnt += 2;
        
        double prev_y = y;
        y += m;

        if (floor(prev_y) != floor(y))
            steps_cnt++;
    }
    return {pixels_cnt, steps_cnt};
}

void DrawDisk(QPainter &painter, int points_cnt, DrawMode mode)
{
    int half_width = painter.device()->width() / 2;
    int half_height = painter.device()->height() / 2;

    QPoint p_a = {half_width, half_height};
    int R = std::min(half_width, half_height);

    for (int i = 0; i < points_cnt; i++)
    {
        double phi = 2 * M_PI * (double)i / points_cnt;
        int x = p_a.x() + R * cos(phi);
        int y = p_a.y() + R * sin(phi);
        QPoint p_b = {x, y};
        switch (mode)
        {
        case LIB:
            DrawLineStandart(painter, p_a, p_b);
            break;
        case DDA:
            DrawLineDigitalDifferentialAnalyzer(painter, p_a, p_b);
            break;
        case BRS_INT:
            DrawLineBresenhamInt(painter, p_a, p_b);
            break;
        case BRS_FLOAT:
            DrawLineBresenhamFloat(painter, p_a, p_b);
            break;
        case BRS_AA:
            DrawLineBresenhamAntialiasing(painter, p_a, p_b);
            break;
        case WU:
            DrawLineWu(painter, p_a, p_b);
            break;
        default:
            break;
        }
    }
}

static void DrawPixel(QPainter &painter, int x, int y)
{
    painter.drawPoint(x, y);
}

static void DrawPixel(QPainter &painter, int x, int y, double intensity)
{
    QColor color = painter.pen().color();
    color.setAlpha(intensity);

    painter.setPen(color);
    painter.drawPoint(x, y);
}

static int sign(int val)
{
    if (val < 0)
        return -1;
    else if (val > 0)
        return 1;
    else
        return val;
}

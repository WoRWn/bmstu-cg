#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <QPoint>
#include <QPainter>

typedef struct
{
    int pixel_cnt;
    int steps_cnt;
} DrawLineData;

typedef enum
{
    LIB,
    DDA,
    BRS_FLOAT,
    BRS_INT,
    BRS_AA,
    WU
} DrawMode;

DrawLineData DrawLineStandart(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
DrawLineData DrawLineDigitalDifferentialAnalyzer(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
DrawLineData DrawLineBresenhamInt(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
DrawLineData DrawLineBresenhamFloat(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
DrawLineData DrawLineBresenhamAntialiasing(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
DrawLineData DrawLineWu(QPainter &painter, const QPoint &p_a, const QPoint &p_b);
void DrawDisk(QPainter &painter, int points_cnt, DrawMode mode);

#endif

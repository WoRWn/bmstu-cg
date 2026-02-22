#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <vector>
#include <QPointF>

using namespace std;

typedef struct line_coeff
{
    double A;
    double B;
    double C;
} line_coeff_t;

typedef struct vect
{

    double dx;
    double dy;
} vector_t;

vector<QPointF> max_circle_intersection_area(vector<QPointF> points);
QPointF calc_circle_center(QPointF point_a, QPointF point_b, QPointF point_c);
double calc_line_len(QPointF point_a, QPointF point_b);
QPointF point_init(void);
int is_point_unique(vector<QPointF> points, QPointF point);

#endif

#pragma once

#include <QPoint>
#include <QVector2D>
#include <vector>
#include <cmath>

struct Point2D
{
    double x, y;

    Point2D() : x(0), y(0) {}
    Point2D(double x, double y) : x(x), y(y) {}
    Point2D(const QPoint &p) : x(p.x()), y(p.y()) {}

    Point2D operator+(const Point2D &p) const { return Point2D(x + p.x, y + p.y); }
    Point2D operator-(const Point2D &p) const { return Point2D(x - p.x, y - p.y); }
    Point2D operator*(double t) const { return Point2D(x * t, y * t); }

    double dot(const Point2D &p) const { return x * p.x + y * p.y; }
};

struct Segment
{
    Point2D p1;
    Point2D p2;
};

struct Edge
{
    Point2D point;
    Point2D normal;
};

using SegmentList = std::vector<Segment>;
using EdgeList = std::vector<Edge>;

EdgeList createPolygonEdges(const std::vector<QPoint> &polygon);

bool clipSegmentCyrusBeck(
    Point2D &p1,
    Point2D &p2,
    const EdgeList &edges
);

SegmentList clipSegments(
    const SegmentList &segments,
    const EdgeList &edges
);

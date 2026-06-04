#pragma once
#include <QPoint>
#include <vector>

struct Edge {
    QPoint point;
    QPoint normal;
};

using EdgeList = std::vector<Edge>;
using Polygon = std::vector<QPoint>;

EdgeList createPolygonEdges(const std::vector<QPoint> &polygon);
bool isConvex(const std::vector<QPoint> &polygon);
Polygon clipPolygonSutherlandHodgman(const Polygon &subject, const EdgeList &clipperEdges);
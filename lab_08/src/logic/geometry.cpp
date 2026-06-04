#include "geometry.h"
#include <algorithm>
#include <cmath>

EdgeList createPolygonEdges(const std::vector<QPoint> &polygon)
{
    EdgeList edges;
    if (polygon.size() < 3) return edges;

    double cx = 0, cy = 0;
    for (const auto &p : polygon) { cx += p.x(); cy += p.y(); }
    cx /= polygon.size(); cy /= polygon.size();

    for (size_t i = 0; i < polygon.size(); i++)
    {
        Point2D p1(polygon[i]);
        Point2D p2(polygon[(i + 1) % polygon.size()]);
        Point2D edge = p2 - p1;
        Point2D normal(-edge.y, edge.x);
        double len = std::sqrt(normal.dot(normal));
        if (len > 0) normal = normal * (1.0 / len);

        Point2D mid = (p1 + p2) * 0.5;
        Point2D toCenter(cx - mid.x, cy - mid.y);
        if (normal.dot(toCenter) < 0)
        {
            normal = normal * -1.0;
        }
        edges.push_back({p1, normal});
    }
    return edges;
}

bool clipSegmentCyrusBeck(Point2D &p1, Point2D &p2, const EdgeList &edges)
{
    double t0 = 0.0;
    double t1 = 1.0;
    Point2D d = p2 - p1;

    for (const auto &e : edges)
    {
        Point2D w = p1 - e.point;
        double dn = d.dot(e.normal);
        double wn = w.dot(e.normal);

        if (std::abs(dn) < 1e-10)
        {
            if (wn < 0) return false;
            continue;
        }

        double t = -wn / dn;
        if (dn > 0)
        {
            if (t > t0) t0 = t;
        }
        else
        {
            if (t < t1) t1 = t;
        }

        if (t1 < t0 - 1e-9) return false;
    }

    p1 = p1 + d * t0;
    p2 = p1 + d * (t1 - t0);
    return true;
}

SegmentList clipSegments(const SegmentList &segments, const EdgeList &edges)
{
    SegmentList result;
    for (const auto &seg : segments)
    {
        Point2D p1 = seg.p1;
        Point2D p2 = seg.p2;
        if (clipSegmentCyrusBeck(p1, p2, edges))
        {
            result.push_back({p1, p2});
        }
    }
    return result;
}
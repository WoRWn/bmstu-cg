#include "geometry.h"
#include <algorithm>
#include <cmath>

EdgeList createPolygonEdges(const std::vector<QPoint> &polygon)
{
    EdgeList edges;
    if (polygon.size() < 3) 
        return edges;

    double cx = 0, cy = 0;
    for (const auto &p : polygon) 
    { 
        cx += p.x(); 
        cy += p.y(); 
    }
    cx /= polygon.size(); 
    cy /= polygon.size();
    
    for (size_t i = 0; i < polygon.size(); i++)
    {
        QPoint p1 = polygon[i];
        QPoint p2 = polygon[(i + 1) % polygon.size()];
        int dx = p2.x() - p1.x();
        int dy = p2.y() - p1.y();
        QPoint normal(-dy, dx);
        double len = std::sqrt(normal.x() * normal.x() + normal.y() * normal.y());
        if (len > 0)
            normal = QPoint(static_cast<int>(normal.x() * 1000 / len), static_cast<int>(normal.y() * 1000 / len));
        double midX = (p1.x() + p2.x()) * 0.5;
        double midY = (p1.y() + p2.y()) * 0.5;
        double toCenterX = cx - midX;
        double toCenterY = cy - midY;
        double dot = normal.x() * toCenterX + normal.y() * toCenterY;
        if (dot < 0)
            normal = QPoint(-normal.x(), -normal.y());
        edges.push_back({p1, normal});
    }
    return edges;
}

bool isConvex(const std::vector<QPoint> &polygon)
{
    if (polygon.size() < 3) return false;
    int sign = 0;
    size_t n = polygon.size();
    for (size_t i = 0; i < n; i++)
    {
        long long x1 = polygon[i].x() - polygon[(i + 1) % n].x();
        long long y1 = polygon[i].y() - polygon[(i + 1) % n].y();
        long long x2 = polygon[(i + 1) % n].x() - polygon[(i + 2) % n].x();
        long long y2 = polygon[(i + 1) % n].y() - polygon[(i + 2) % n].y();
        long long cross = x1 * y2 - y1 * x2;
        if (std::abs(cross) < 1e-5) continue;
        int currentSign = (cross > 0) ? 1 : -1;
        if (sign == 0) sign = currentSign;
        else if (sign != currentSign) return false;
    }
    return true;
}

bool isInside(const QPoint &p, const Edge &e)
{
    long long dx = p.x() - e.point.x();
    long long dy = p.y() - e.point.y();
    long long dot = static_cast<long long>(e.normal.x()) * dx + static_cast<long long>(e.normal.y()) * dy;
    return dot >= 0;
}

QPoint computeIntersection(const QPoint &p1, const QPoint &p2, const Edge &e)
{
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    double wX = p1.x() - e.point.x();
    double wY = p1.y() - e.point.y();
    double dn = dx * e.normal.x() + dy * e.normal.y();
    double wn = wX * e.normal.x() + wY * e.normal.y();
    if (std::abs(dn) < 1e-10) return p1;
    double t = -wn / dn;
    t = std::max(0.0, std::min(1.0, t));
    return QPoint(static_cast<int>(p1.x() + t * dx), static_cast<int>(p1.y() + t * dy));
}

Polygon clipPolygonSutherlandHodgman(const Polygon &subject, const EdgeList &clipperEdges)
{
    Polygon outputList = subject;
    for (const auto &edge : clipperEdges)
    {
        Polygon inputList = outputList;
        outputList.clear();
        if (inputList.empty()) break;
        QPoint S = inputList.back();
        for (const auto &E : inputList)
        {
            bool E_inside = isInside(E, edge);
            bool S_inside = isInside(S, edge);
            if (E_inside)
            {
                if (!S_inside)
                    outputList.push_back(computeIntersection(S, E, edge));
                outputList.push_back(E);
            }
            else if (S_inside)
                outputList.push_back(computeIntersection(S, E, edge));
            S = E;
        }
    }
    return outputList;
}
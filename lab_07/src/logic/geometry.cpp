#include "geometry.h"
#include <cmath>

OutCode computeOutCode(int x, int y, int xMin, int xMax, int yMin, int yMax)
{
    OutCode code = INSIDE;
    if (x < xMin)
        code = static_cast<OutCode>(code | LEFT);
    else if (x > xMax)
        code = static_cast<OutCode>(code | RIGHT);    
    
    if (y < yMin)
        code = static_cast<OutCode>(code | BOTTOM);
    else if (y > yMax)
        code = static_cast<OutCode>(code | TOP);    
    return code;
}

bool clipSegmentCohenSutherland(int &x1, int &y1, int &x2, int &y2, int xMin, int xMax, int yMin, int yMax)
{
    OutCode outcode1 = computeOutCode(x1, y1, xMin, xMax, yMin, yMax);
    OutCode outcode2 = computeOutCode(x2, y2, xMin, xMax, yMin, yMax);

    bool accept = false;

    while (true)
    {
        if ((outcode1 | outcode2) == INSIDE)
        {
            accept = true;
            break;
        }
        if ((outcode1 & outcode2) != INSIDE)
        {
            accept = false;
            break;
        }
        OutCode outcodeOut = (outcode1 != INSIDE) ? outcode1 : outcode2;
        double x = 0, y = 0;
        if (outcodeOut & TOP)
        {
            y = yMax;
            x = x1 + (double)(x2 - x1) * (yMax - y1) / (y2 - y1);
        }
        else if (outcodeOut & BOTTOM)
        {
            y = yMin;
            x = x1 + (double)(x2 - x1) * (yMin - y1) / (y2 - y1);
        }
        else if (outcodeOut & RIGHT)
        {
            x = xMax;
            y = y1 + (double)(y2 - y1) * (xMax - x1) / (x2 - x1);
        }
        else if (outcodeOut & LEFT)
        {
            x = xMin;
            y = y1 + (double)(y2 - y1) * (xMin - x1) / (x2 - x1);
        }
        if (outcodeOut == outcode1)
        {
            x1 = (int)x;
            y1 = (int)y;
            outcode1 = computeOutCode(x1, y1, xMin, xMax, yMin, yMax);
        }
        else
        {
            x2 = (int)x;
            y2 = (int)y;
            outcode2 = computeOutCode(x2, y2, xMin, xMax, yMin, yMax);
        }
    }
    return accept;
}

SegmentList clipSegments(const SegmentList &segments, int xMin, int xMax, int yMin, int yMax)
{
    SegmentList result;

    for (const auto &seg : segments)
    {
        int x1 = seg.p1.x();
        int y1 = seg.p1.y();
        int x2 = seg.p2.x();
        int y2 = seg.p2.y();

        if (clipSegmentCohenSutherland(x1, y1, x2, y2, xMin, xMax, yMin, yMax))
            result.push_back({{x1, y1}, {x2, y2}});
    }
    return result;
}
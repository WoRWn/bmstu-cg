#pragma once

#include <QPoint>
#include <QRect>
#include <QLine>
#include <vector>

struct Segment
{
    QPoint p1;
    QPoint p2;
};

using SegmentList = std::vector<Segment>;

enum OutCode
{
    INSIDE = 0, 
    LEFT = 1,   
    RIGHT = 2,    
    BOTTOM = 4, 
    TOP = 8      
};

OutCode computeOutCode(int x, int y, int xMin, int xMax, int yMin, int yMax);
bool clipSegmentCohenSutherland(int &x1, int &y1, int &x2, int &y2, int xMin, int xMax, int yMin, int yMax);
SegmentList clipSegments(const SegmentList &segments, int xMin, int xMax, int yMin, int yMax);
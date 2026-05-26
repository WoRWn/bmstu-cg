#include "geometry.h"
#include <QPainter>
#include <algorithm>

FloatingHorizon::FloatingHorizon(int w, int h) : width(w), height(h)
{
    image = QImage(w, h, QImage::Format_RGB32);
    upHorizon.resize(w, std::numeric_limits<double>::max());
    downHorizon.resize(w, std::numeric_limits<double>::lowest());
    clear();
}

void FloatingHorizon::clear()
{
    image.fill(Qt::white);
    std::fill(upHorizon.begin(), upHorizon.end(), std::numeric_limits<double>::max());
    std::fill(downHorizon.begin(), downHorizon.end(), std::numeric_limits<double>::lowest());
}

void FloatingHorizon::drawLine(const QPoint& p1, const QPoint& p2, QRgb color)
{
    if (p1.x() == p2.x() && p1.y() == p2.y())
    {
        if (p1.x() >= 0 && p1.x() < width && p1.y() >= 0 && p1.y() < height)
            image.setPixel(p1.x(), p1.y(), color);
        return;
    }

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing, false);
    painter.setPen(QPen(QColor(color), 1, Qt::SolidLine));
    painter.drawLine(p1, p2);
}

QPoint FloatingHorizon::project(double x, double y, double z,
                                double xMin, double xMax, double zMin, double zMax,
                                const QMatrix4x4& t, double scale) const
{
    double cx = (xMin + xMax) / 2.0;
    double cz = (zMin + zMax) / 2.0;
    QVector3D p = t.map(QVector3D(x - cx, y, z - cz));
    return QPoint(static_cast<int>(static_cast<double>(width) / 2 + p.x() * scale),
                  static_cast<int>(static_cast<double>(height) / 2 - p.y() * scale));
}

std::pair<int, int> FloatingHorizon::findValidBounds(const SliceData& slice) const
{
    int leftIdx = -1, rightIdx = -1;
    for (size_t i = 0; i < slice.points.size(); ++i)
    {
        if (slice.visible[i] || (slice.points[i].x() >= 0 && slice.points[i].x() < width))
        {
            if (leftIdx < 0) leftIdx = i;
            rightIdx = i;
        }
    }
    return {leftIdx, rightIdx};
}

void FloatingHorizon::processInitialSlices(const SliceData& prev, SliceData& curr, int leftIdx, int rightIdx)
{
    for (int i = leftIdx; i <= rightIdx; ++i)
    {
        if (curr.points[i].x() < 0 || curr.points[i].x() >= width) continue;
        int x = curr.points[i].x();
        int y = curr.points[i].y();
        upHorizon[x] = std::min(upHorizon[x], (double)y);
        downHorizon[x] = std::max(downHorizon[x], (double)y);
        curr.visible[i] = true;
    }

    if (prev.points.size() == curr.points.size())
    {
        auto bounds = findValidBounds(prev);
        if (bounds.first >= 0 && bounds.second >= 0)
        {
            drawLine(prev.points[bounds.first], curr.points[leftIdx], qRgb(128, 128, 128));
            drawLine(prev.points[bounds.second], curr.points[rightIdx], qRgb(128, 128, 128));
        }
    }
}

void FloatingHorizon::drawSliceConnections(const SliceData& prev, const SliceData& curr, int prevLeft, int prevRight, int currLeft, int currRight)
{
    if (prevLeft >= 0 && prevRight >= 0 && currLeft >= 0 && currRight >= 0)
    {
        if (prevLeft < (int)prev.points.size() && currLeft < (int)curr.points.size())
            drawLine(prev.points[prevLeft], curr.points[currLeft], qRgb(128, 128, 128));
        if (prevRight < (int)prev.points.size() && currRight < (int)curr.points.size())
            drawLine(prev.points[prevRight], curr.points[currRight], qRgb(128, 128, 128));
    }
}

void FloatingHorizon::renderVisibleSegments(SliceData& curr, int leftIdx, int rightIdx)
{
    QPoint lastPt;
    bool lastVis = false;
    bool first = true;

    for (int i = leftIdx; i <= rightIdx; ++i)
    {
        if (curr.points[i].x() < 0 || curr.points[i].x() >= width) continue;

        QPoint pt = curr.points[i];
        bool vis = false;

        if (pt.y() < upHorizon[pt.x()])
        {
            vis = true;
            upHorizon[pt.x()] = pt.y();
        }
        else if (pt.y() > downHorizon[pt.x()])
        {
            vis = true;
            downHorizon[pt.x()] = pt.y();
        }

        curr.visible[i] = vis;

        if (first)
        {
            lastPt = pt;
            lastVis = vis;
            first = false;
            continue;
        }

        if (vis && lastVis)
        {
            drawLine(lastPt, pt, qRgb(0, 0, 0));
        }
        else if (vis && !lastVis)
        {
            double dy = pt.y() - lastPt.y();
            if (std::abs(dy) > 1e-10)
            {
                double horizonY = (pt.y() < upHorizon[pt.x()]) ? upHorizon[pt.x()] : downHorizon[pt.x()];
                double t = (horizonY - lastPt.y()) / dy;
                if (t >= 0 && t <= 1)
                {
                    QPoint inter(lastPt.x() + static_cast<int>(t * (pt.x() - lastPt.x())),
                                 lastPt.y() + static_cast<int>(t * dy));
                    drawLine(inter, pt, qRgb(0, 0, 0));
                }
                else
                {
                    drawLine(pt, pt, qRgb(0, 0, 0));
                }
            }
            else
            {
                drawLine(pt, pt, qRgb(0, 0, 0));
            }
        }
        else if (!vis && lastVis)
        {
            double dy = pt.y() - lastPt.y();
            if (std::abs(dy) > 1e-10)
            {
                double horizonY = (lastPt.y() < upHorizon[lastPt.x()]) ? upHorizon[lastPt.x()] : downHorizon[lastPt.x()];
                double t = (horizonY - lastPt.y()) / dy;
                if (t >= 0 && t <= 1)
                {
                    QPoint inter(lastPt.x() + static_cast<int>(t * (pt.x() - lastPt.x())),
                                 lastPt.y() + static_cast<int>(t * dy));
                    drawLine(lastPt, inter, qRgb(0, 0, 0));
                }
            }
        }

        lastPt = pt;
        lastVis = vis;
    }
}

template<typename Func>
void FloatingHorizon::drawSurface(const std::vector<Func>& surfaceFuncs,
                                  double xMin, double xMax, double xStep,
                                  double zMin, double zMax, double zStep,
                                  const QMatrix4x4& transform, double scale)
{
    clear();

    for (const auto& func : surfaceFuncs)
    {
        SliceData prevSlice;
        SliceData currSlice;

        for (double z = zMin; z <= zMax + 1e-9; z += zStep)
        {
            currSlice.points.clear();
            currSlice.visible.clear();

            for (double x = xMin; x <= xMax + 1e-9; x += xStep)
            {
                double yVal = func(x, z);
                if (!std::isfinite(yVal))
                {
                    currSlice.points.emplace_back(0, 0);
                    currSlice.visible.emplace_back(false);
                    continue;
                }

                QPoint p = project(x, yVal, z, xMin, xMax, zMin, zMax, transform, scale);
                if (p.x() < 0 || p.x() >= width)
                {
                    currSlice.points.emplace_back(0, 0);
                    currSlice.visible.emplace_back(false);
                    continue;
                }

                currSlice.points.push_back(p);
                currSlice.visible.emplace_back(false);
            }

            if (currSlice.points.empty())
            {
                prevSlice = currSlice;
                continue;
            }

            auto bounds = findValidBounds(currSlice);
            int leftIdx = bounds.first;
            int rightIdx = bounds.second;
            if (leftIdx < 0)
            {
                prevSlice = currSlice;
                continue;
            }

            if (z == zMin || z == zMin + zStep)
            {
                processInitialSlices(prevSlice, currSlice, leftIdx, rightIdx);
                prevSlice = currSlice;
                continue;
            }

            auto prevBounds = findValidBounds(prevSlice);
            drawSliceConnections(prevSlice, currSlice, prevBounds.first, prevBounds.second, leftIdx, rightIdx);
            renderVisibleSegments(currSlice, leftIdx, rightIdx);

            prevSlice = currSlice;
        }
    }
}

template void FloatingHorizon::drawSurface<std::function<double(double, double)>>(
    const std::vector<std::function<double(double, double)>>&, double, double, double,
    double, double, double, const QMatrix4x4&, double);

QPointF rotatePoint2D(const QPointF& point, double angleRad)
{
    double c = cos(angleRad);
    double s = sin(angleRad);
    return QPointF(point.x() * c - point.y() * s, point.x() * s + point.y() * c);
}
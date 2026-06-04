#ifndef GEOMETRY_H
#define GEOMETRY_H

#include <QPoint>
#include <QPointF>
#include <QImage>
#include <QVector>
#include <QMatrix4x4>
#include <vector>
#include <cmath>

class FloatingHorizon
{
public:
    FloatingHorizon(int width, int height);
    void clear();

    template<typename Func>
    void drawSurface(const std::vector<Func>& surfaceFuncs,
                     double xMin, double xMax, double xStep,
                     double zMin, double zMax, double zStep,
                     const QMatrix4x4& transform,
                     double scale = 20.0);

    const QImage& getImage() const { return image; }

private:
    struct SliceData
    {
        std::vector<QPoint> points;
        std::vector<bool> visible;
    };

    QImage image;
    int width;
    int height;
    QVector<double> upHorizon;
    QVector<double> downHorizon;

    void drawLine(const QPoint& p1, const QPoint& p2, QRgb color);
    QPoint project(double x, double y, double z,
                   double xMin, double xMax, double zMin, double zMax,
                   const QMatrix4x4& transform, double scale) const;

    std::pair<int, int> findValidBounds(const SliceData& slice) const;
    void processInitialSlices(const SliceData& prev, SliceData& curr, int leftIdx, int rightIdx);
    void drawSliceConnections(const SliceData& prev, const SliceData& curr,
                              int prevLeft, int prevRight, int currLeft, int currRight);
    void renderVisibleSegments(SliceData& curr, int leftIdx, int rightIdx);
};

inline double degToRad(double deg) { return deg * M_PI / 180.0; }
QPointF rotatePoint2D(const QPointF& point, double angleRad);

#endif
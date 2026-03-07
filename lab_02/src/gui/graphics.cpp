#include "graphics.h"
#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QPen>
#include <QBrush>
#include <QPainterPath>
#include <cmath>
#include <vector>

#define MIN_POINTS_CNT 30
#define BORDER_WIDTH 6

static QPointF LocalToWorld(const double u, const double v, const CoordSystem &coord_system);
static void DrawCircle(QGraphicsScene *scene, const QPointF &center, const QPointF &point, const QPen &pen, const QBrush &brush);
static void DrawFreddysHead(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysHatBottom(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysHatTop(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysLeftEar(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysRightEar(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysBrows(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysEyes(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysMouth(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysMuzzle(QGraphicsScene *scene, const CoordSystem &coord_system);
static void DrawFreddysNose(QGraphicsScene *scene, const CoordSystem &coord_system);

void DrawFreddy(QGraphicsScene *scene, const CoordSystem &coord_system) 
{
    if (!scene)
        return;
    scene->clear();

    DrawFreddysHead(scene, coord_system);
    DrawFreddysHatBottom(scene, coord_system);
    DrawFreddysHatTop(scene, coord_system);
    DrawFreddysLeftEar(scene, coord_system);
    DrawFreddysRightEar(scene, coord_system);
    DrawFreddysBrows(scene, coord_system);
    DrawFreddysEyes(scene, coord_system);
    DrawFreddysMouth(scene, coord_system);
    DrawFreddysMuzzle(scene, coord_system);
    DrawFreddysNose(scene, coord_system);
}

static QPointF LocalToWorld(const double u, const double v, const CoordSystem &coord_system) 
{
    QPointF basis_x = coord_system.X - coord_system.O;
    QPointF basis_y = coord_system.Y - coord_system.O;

    QPointF world_point = coord_system.O + u * basis_x + v * basis_y;
    return QPointF(world_point.x(), world_point.y());
}

static void DrawCircle(QGraphicsScene *scene, const QPointF &center, const QPointF &point, const QPen &pen, const QBrush &brush)
{
    if (!scene)
        return;

    double dx = point.x() - center.x();
    double dy = point.y() - center.y();
    double r = sqrt(dx * dx + dy * dy);

    size_t points_cnt = 100;
    QPolygonF circle_points;
    for (size_t t = 0; t < points_cnt; t++)
    {
        double angle = 2 * M_PI * t / points_cnt;
        double x = center.x() + r * cos(angle);
        double y = center.y() + r * sin(angle);
        circle_points << QPointF(x, y);
    }
    scene->addPolygon(circle_points, pen, brush);
}

static void DrawFreddysHatTop(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(BORDER_WIDTH);               
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(40, 40, 40));

    QPainterPath totalPath;

    totalPath.moveTo(LocalToWorld(302.42255, 164.75325, coord_system));

    totalPath.cubicTo(
        LocalToWorld(299.17069, 95.38034, coord_system), 
        LocalToWorld(286.16327, 46.60251, coord_system), 
        LocalToWorld(286.16327, 46.60251, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(384.80288, 19.50372, coord_system),
        LocalToWorld(519.21290, 46.60251, coord_system), 
        LocalToWorld(519.21290, 46.60251, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(502.95363, 120.31123, coord_system),
        LocalToWorld(504.03758, 165.83720, coord_system), 
        LocalToWorld(504.03758, 165.83720, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(432.49676, 149.57793, coord_system),
        LocalToWorld(302.42255, 164.75325, coord_system),
        LocalToWorld(302.42255, 164.75325, coord_system)
    );

    totalPath.closeSubpath();

    scene->addPath(totalPath, pen, brush);
}

static void DrawFreddysHatBottom(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(BORDER_WIDTH);               
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(40, 40, 40));

    QPainterPath totalPath;

    totalPath.moveTo(LocalToWorld(273.77451, 198.63301, coord_system));

    totalPath.cubicTo(
        LocalToWorld(396.10746, 161.69530, coord_system),
        LocalToWorld(537.31093, 197.18448, coord_system),
        LocalToWorld(537.31093, 197.18448, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(538.61234, 163.14384, coord_system),
        LocalToWorld(535.35881, 168.21373, coord_system),
        LocalToWorld(535.35881, 168.21373, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(456.62324, 157.3497, coord_system),
        LocalToWorld(402.61453, 157.3497, coord_system),
        LocalToWorld(402.61453, 157.3497, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(313.46765, 158.79823, coord_system),
        LocalToWorld(272.47309, 168.93799, coord_system),
        LocalToWorld(272.47309, 168.93799, coord_system)
    );

    totalPath.cubicTo(
        LocalToWorld(271.82238, 189.21752, coord_system),
        LocalToWorld(273.77451, 198.63301, coord_system),
        LocalToWorld(273.77451, 198.63301, coord_system)
    );

    totalPath.closeSubpath();

    scene->addPath(totalPath, pen, brush);
}

static void DrawFreddysHead(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    QPen pen;
    pen.setColor(Qt::black);         
    pen.setWidth(BORDER_WIDTH);               
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(139, 69, 19));

    QPainterPath totalPath;
    totalPath.moveTo(LocalToWorld(202.75965, 548.34371, coord_system));

    totalPath.cubicTo(
        LocalToWorld(170.8792, 656.73724, coord_system),
        LocalToWorld(244.84184, 684.79203, coord_system),
        LocalToWorld(244.84184, 684.79203, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(409.34495, 768.95641, coord_system),
        LocalToWorld(552.16936, 689.8929, coord_system),
        LocalToWorld(552.16936, 689.8929, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(647.81071, 649.08593, coord_system),
        LocalToWorld(604.4533, 547.06849, coord_system),
        LocalToWorld(604.4533, 547.06849, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(664.38854, 499.88543, coord_system),
        LocalToWorld(659.28767, 468.00498, coord_system),
        LocalToWorld(659.28767, 468.00498, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(666.93898, 423.37235, coord_system),
        LocalToWorld(623.58157, 381.29016, coord_system),
        LocalToWorld(623.58157, 381.29016, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(614.65504, 223.16314, coord_system),
        LocalToWorld(540.6924, 197.65878, coord_system),
        LocalToWorld(540.6924, 197.65878, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(428.47322, 151.75093, coord_system),
        LocalToWorld(271.62142, 192.55791, coord_system),
        LocalToWorld(271.62142, 192.55791, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(192.55791, 256.3188, coord_system),
        LocalToWorld(190.00747, 332.83188, coord_system),
        LocalToWorld(190.00747, 332.83188, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(187.45704, 380.01494, coord_system),
        LocalToWorld(186.18182, 381.29016, coord_system),
        LocalToWorld(186.18182, 381.29016, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(127.52179, 442.50062, coord_system),
        LocalToWorld(155.57659, 492.23412, coord_system),
        LocalToWorld(155.57659, 492.23412, coord_system)
    );
    totalPath.cubicTo(
        LocalToWorld(167.05355, 513.91283, coord_system),
        LocalToWorld(202.75965, 548.34371, coord_system),
        LocalToWorld(202.75965, 548.34371, coord_system)
    );

    totalPath.closeSubpath();
    scene->addPath(totalPath, pen, brush);
}

static void DrawFreddysLeftEar(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    if (!scene)
        return;

    QPen pen(Qt::black);
    pen.setWidth(BORDER_WIDTH);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(139, 69, 19));

    double cx = 133.62479;
    double cy = 237.94806;
    double r = 83.464294;

    DrawCircle(scene, LocalToWorld(cx, cy, coord_system), LocalToWorld(cx + r, cy, coord_system), pen, brush);

    QPen innerPen(Qt::black);
    innerPen.setWidth(BORDER_WIDTH / 2);
    innerPen.setJoinStyle(Qt::RoundJoin);
    innerPen.setCapStyle(Qt::RoundCap);

    QBrush innerBrush(QColor("#b56734"));

    QPainterPath innerPath;
    innerPath.moveTo(LocalToWorld(190.71468, 215.08783, coord_system));

    innerPath.cubicTo(
        LocalToWorld(189.63073, 274.70518, coord_system),
        LocalToWorld(147.35661, 294.21631, coord_system),
        LocalToWorld(147.35661, 294.21631, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(90.991118, 305.05583, coord_system),
        LocalToWorld(75.815788, 231.34711, coord_system),
        LocalToWorld(75.815788, 231.34711, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(83.403458, 182.56928, coord_system),
        LocalToWorld(126.76153, 190.15694, coord_system),
        LocalToWorld(126.76153, 190.15694, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(185.29492, 191.24089, coord_system),
        LocalToWorld(190.71468, 215.08783, coord_system),
        LocalToWorld(190.71468, 215.08783, coord_system)
    );

    innerPath.closeSubpath();
    scene->addPath(innerPath, innerPen, innerBrush);
}

static void DrawFreddysRightEar(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    if (!scene)
        return;

    QPen pen(Qt::black);
    pen.setWidth(BORDER_WIDTH);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(139, 69, 19));

    double cx = 676.37521;
    double cy = 237.94806;
    double r = 83.464294;

    DrawCircle(scene, LocalToWorld(cx, cy, coord_system), LocalToWorld(cx + r, cy, coord_system), pen, brush);

    QPen innerPen(Qt::black);
    innerPen.setWidth(BORDER_WIDTH / 2);
    innerPen.setJoinStyle(Qt::RoundJoin);
    innerPen.setCapStyle(Qt::RoundCap);

    QBrush innerBrush(QColor("#b56734"));

    QPainterPath innerPath;
    innerPath.moveTo(LocalToWorld(617.85252, 213.5385, coord_system));

    innerPath.cubicTo(
        LocalToWorld(618.93647, 273.15585, coord_system),
        LocalToWorld(661.21059, 292.66698, coord_system),
        LocalToWorld(661.21059, 292.66698, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(717.57608, 303.50650, coord_system),
        LocalToWorld(732.89334, 229.79528, coord_system),
        LocalToWorld(732.89334, 229.79528, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(725.30567, 181.01745, coord_system),
        LocalToWorld(681.94760, 188.60511, coord_system),
        LocalToWorld(681.94760, 188.60511, coord_system)
    );

    innerPath.cubicTo(
        LocalToWorld(623.41421, 189.68906, coord_system),
        LocalToWorld(617.85252, 213.5385, coord_system),
        LocalToWorld(617.85252, 213.5385, coord_system)
    );

    innerPath.closeSubpath();
    scene->addPath(innerPath, innerPen, innerBrush);
}

static void DrawFreddysBrows(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    QPen pen(Qt::black);
    pen.setWidth(BORDER_WIDTH / 2);
    pen.setJoinStyle(Qt::RoundJoin);
    pen.setCapStyle(Qt::RoundCap);

    QBrush brush(QColor(40, 40, 40));

    QPainterPath leftBrow;
    leftBrow.moveTo(LocalToWorld(364.20779, 285.07932, coord_system));

    leftBrow.cubicTo(
        LocalToWorld(308.92625, 259.06448, coord_system),
        LocalToWorld(268.82005, 277.49165, coord_system),
        LocalToWorld(268.82005, 277.49165, coord_system)
    );

    leftBrow.cubicTo(
        LocalToWorld(242.80520, 288.33117, coord_system),
        LocalToWorld(272.07190, 314.34602, coord_system),
        LocalToWorld(272.07190, 314.34602, coord_system)
    );

    leftBrow.cubicTo(
        LocalToWorld(299.17069, 288.33118, coord_system),
        LocalToWorld(357.70409, 297.00279, coord_system),
        LocalToWorld(357.70409, 297.00279, coord_system)
    );

    leftBrow.cubicTo(
        LocalToWorld(365.29175, 294.83489, coord_system),
        LocalToWorld(364.20779, 285.07932, coord_system),
        LocalToWorld(364.20779, 285.07932, coord_system)
    );

    leftBrow.closeSubpath();
    scene->addPath(leftBrow, pen, brush);

    QPainterPath rightBrow;
    rightBrow.moveTo(LocalToWorld(446.58814, 282.91142, coord_system));

    rightBrow.cubicTo(
        LocalToWorld(446.58814, 282.91142, coord_system),
        LocalToWorld(505.12153, 256.89657, coord_system),
        LocalToWorld(548.47961, 278.57561, coord_system)
    );

    rightBrow.cubicTo(
        LocalToWorld(560.40308, 304.59045, coord_system),
        LocalToWorld(538.72403, 312.17811, coord_system),
        LocalToWorld(538.72403, 312.17811, coord_system)
    );

    rightBrow.cubicTo(
        LocalToWorld(505.12153, 289.41512, coord_system),
        LocalToWorld(452.00789, 293.75093, coord_system),
        LocalToWorld(452.00789, 293.75093, coord_system)
    );

    rightBrow.cubicTo(
        LocalToWorld(439.00047, 285.07931, coord_system),
        LocalToWorld(446.58814, 282.91142, coord_system),
        LocalToWorld(446.58814, 282.91142, coord_system)
    );

    rightBrow.closeSubpath();
    scene->addPath(rightBrow, pen, brush);
}

static void DrawFreddysEyes(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    if (!scene)
        return;

    QPen thinPen(Qt::black);
    thinPen.setWidth(BORDER_WIDTH / 2);
    thinPen.setJoinStyle(Qt::RoundJoin);
    thinPen.setCapStyle(Qt::RoundCap);

    QBrush whiteBrush(Qt::white);
    
    double r_white = 51.487709;
    DrawCircle(scene, LocalToWorld(318.13986, 370.16949, coord_system), LocalToWorld(318.13986 + r_white, 370.16949, coord_system), thinPen, whiteBrush);
    DrawCircle(scene, LocalToWorld(490.7099, 369.79382, coord_system), LocalToWorld(490.7099 + r_white, 369.79382, coord_system), thinPen, whiteBrush);

    QBrush hatBrush(QColor("#2b1d0e"));
    
    QPainterPath leftLid;
    leftLid.moveTo(LocalToWorld(368.54361, 351.62014, coord_system));
    leftLid.cubicTo(LocalToWorld(355.53618, 308.26207, coord_system), LocalToWorld(318.68182, 314.76578, coord_system), LocalToWorld(318.68182, 314.76578, coord_system));
    leftLid.cubicTo(LocalToWorld(268.82004, 325.60529, coord_system), LocalToWorld(264.48423, 360.29175, coord_system), LocalToWorld(264.48423, 360.29175, coord_system));
    leftLid.cubicTo(LocalToWorld(316.51392, 320.18553, coord_system), LocalToWorld(368.54361, 351.62014, coord_system), LocalToWorld(368.54361, 351.62014, coord_system));
    leftLid.closeSubpath();
    scene->addPath(leftLid, thinPen, hatBrush);

    QPainterPath rightLid;
    rightLid.moveTo(LocalToWorld(442.25233, 349.45223, coord_system));
    rightLid.cubicTo(LocalToWorld(463.93136, 290.91884, coord_system), LocalToWorld(522.46476, 324.52134, coord_system), LocalToWorld(522.46476, 324.52134, coord_system));
    rightLid.cubicTo(LocalToWorld(544.14380, 341.86458, coord_system), LocalToWorld(545.22775, 360.29175, coord_system), LocalToWorld(545.22775, 360.29175, coord_system));
    rightLid.cubicTo(LocalToWorld(506.68953, 335.8706, coord_system), LocalToWorld(481.0252, 334.11181, coord_system), LocalToWorld(442.25233, 349.45223, coord_system));
    rightLid.closeSubpath();
    scene->addPath(rightLid, thinPen, hatBrush);

    QColor irisColor("#438deb");
    QPen irisPen(irisColor);
    irisPen.setWidth(BORDER_WIDTH / 2);
    QBrush irisBrush(irisColor);
    
    double r_iris = 24.388914;
    DrawCircle(scene, LocalToWorld(320.30774, 373.42139, coord_system), LocalToWorld(320.30774 + r_iris, 373.42139, coord_system), irisPen, irisBrush);
    DrawCircle(scene, LocalToWorld(490.16953, 373.36664, coord_system), LocalToWorld(490.16953 + r_iris, 373.36664, coord_system), irisPen, irisBrush);

    QBrush blackBrush(Qt::black);
    double r_pupil = 12.103345;
    DrawCircle(scene, LocalToWorld(320.19098, 372.70895, coord_system), LocalToWorld(320.19098 + r_pupil, 372.70895, coord_system), thinPen, blackBrush);
    DrawCircle(scene, LocalToWorld(490.35529, 372.88782, coord_system), LocalToWorld(490.35529 + r_pupil, 372.88782, coord_system), thinPen, blackBrush);
}

static void DrawFreddysMouth(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    QPen mouthPen(Qt::black);
    mouthPen.setWidth(BORDER_WIDTH / 2);
    mouthPen.setJoinStyle(Qt::RoundJoin);
    mouthPen.setCapStyle(Qt::RoundCap);
    QBrush mouthBrush(Qt::black);

    QPainterPath mouthPath;
    mouthPath.moveTo(LocalToWorld(405.03574, 563.09847, coord_system));
    mouthPath.cubicTo(
        LocalToWorld(405.03574, 563.09847, coord_system),
        LocalToWorld(359.70892, 570.07182, coord_system),
        LocalToWorld(251.62191, 552.05732, coord_system)
    );
    mouthPath.cubicTo(
        LocalToWorld(245.81078, 599.70858, coord_system),
        LocalToWorld(274.28532, 602.03303, coord_system),
        LocalToWorld(274.28532, 602.03303, coord_system)
    );
    mouthPath.cubicTo(
        LocalToWorld(342.27554, 622.37199, coord_system),
        LocalToWorld(402.13017, 617.14197, coord_system),
        LocalToWorld(402.13017, 617.14197, coord_system)
    );
    mouthPath.cubicTo(
        LocalToWorld(498.59493, 618.30420, coord_system),
        LocalToWorld(535.20504, 603.19526, coord_system),
        LocalToWorld(535.20504, 603.19526, coord_system)
    );
    mouthPath.cubicTo(
        LocalToWorld(567.16626, 593.31634, coord_system),
        LocalToWorld(558.44956, 552.05732, coord_system),
        LocalToWorld(558.44956, 552.05732, coord_system)
    );
    mouthPath.cubicTo(
        LocalToWorld(493.36491, 567.74737, coord_system),
        LocalToWorld(405.03574, 563.09847, coord_system),
        LocalToWorld(405.03574, 563.09847, coord_system)
    );
    mouthPath.closeSubpath();
    scene->addPath(mouthPath, mouthPen, mouthBrush);

    QPen toothPen(Qt::white);
    toothPen.setWidth(BORDER_WIDTH / 2);
    toothPen.setJoinStyle(Qt::RoundJoin);
    toothPen.setCapStyle(Qt::RoundCap);
    QBrush toothBrush(Qt::white);

QPainterPath tooth1;
    tooth1.moveTo(LocalToWorld(457.05733, 614.38177, coord_system));
    tooth1.cubicTo(
        LocalToWorld(457.05733, 614.38177, coord_system), 
        LocalToWorld(457.68537, 611.08455, coord_system), 
        LocalToWorld(457.37135, 590.04515, coord_system)
    );
    tooth1.cubicTo(
        LocalToWorld(457.37135, 590.04515, coord_system), 
        LocalToWorld(459.09847, 584.23577, coord_system), 
        LocalToWorld(452.97506, 582.03763, coord_system)
    );
    tooth1.cubicTo(
        LocalToWorld(452.97506, 582.03763, coord_system), 
        LocalToWorld(421.88700, 578.89742, coord_system), 
        LocalToWorld(419.37483, 584.54979, coord_system)
    );
    tooth1.cubicTo(
        LocalToWorld(419.37483, 584.54979, coord_system), 
        LocalToWorld(418.90380, 584.71342, coord_system), 
        LocalToWorld(418.90380, 616.58653, coord_system)
    );
    tooth1.closeSubpath();
    scene->addPath(tooth1, toothPen, toothBrush);

    QPainterPath tooth2;
    tooth2.moveTo(LocalToWorld(352.77447, 614.38956, coord_system));
    tooth2.cubicTo(
        LocalToWorld(352.77447, 614.38956, coord_system), 
        LocalToWorld(352.14643, 611.09234, coord_system), 
        LocalToWorld(352.46045, 590.05294, coord_system)
    );
    tooth2.cubicTo(
        LocalToWorld(352.46045, 590.05294, coord_system), 
        LocalToWorld(350.73333, 584.24356, coord_system), 
        LocalToWorld(356.85674, 582.04542, coord_system)
    );
    tooth2.cubicTo(
        LocalToWorld(356.85674, 582.04542, coord_system), 
        LocalToWorld(387.94480, 578.90521, coord_system), 
        LocalToWorld(390.45697, 584.55758, coord_system)
    );
    tooth2.cubicTo(
        LocalToWorld(390.45697, 584.55758, coord_system), 
        LocalToWorld(391.08575, 585.19456, coord_system), 
        LocalToWorld(391.08575, 617.06756, coord_system)
    );
    tooth2.closeSubpath();
    scene->addPath(tooth2, toothPen, toothBrush);

    QPainterPath tooth3;
    tooth3.moveTo(LocalToWorld(467.21557, 613.95279, coord_system));
    tooth3.cubicTo(LocalToWorld(466.97721, 583.44338, coord_system), LocalToWorld(467.57483, 581.90796, coord_system), LocalToWorld(467.57483, 581.90796, coord_system));
    tooth3.cubicTo(LocalToWorld(472.46110, 577.26005, coord_system), LocalToWorld(500.41879, 579.64012, coord_system), LocalToWorld(500.41879, 579.64012, coord_system));
    tooth3.cubicTo(LocalToWorld(506.25848, 583.21544, coord_system), LocalToWorld(504.63204, 588.37343, coord_system), LocalToWorld(504.63204, 588.37343, coord_system));
    tooth3.lineTo(LocalToWorld(504.95101, 608.39523, coord_system));
    tooth3.closeSubpath();
    scene->addPath(tooth3, toothPen, toothBrush);

    QPainterPath tooth4;
    tooth4.moveTo(LocalToWorld(342.59337, 613.47394, coord_system));
    tooth4.cubicTo(LocalToWorld(342.83173, 582.96453, coord_system), LocalToWorld(342.23411, 581.42911, coord_system), LocalToWorld(342.23411, 581.42911, coord_system));
    tooth4.cubicTo(LocalToWorld(337.34784, 576.78120, coord_system), LocalToWorld(309.39015, 579.16127, coord_system), LocalToWorld(309.39015, 579.16127, coord_system));
    tooth4.cubicTo(LocalToWorld(303.55046, 582.73659, coord_system), LocalToWorld(305.17690, 587.89458, coord_system), LocalToWorld(305.17690, 587.89458, coord_system));
    tooth4.lineTo(LocalToWorld(304.85793, 607.91638, coord_system));
    tooth4.closeSubpath();
    scene->addPath(tooth4, toothPen, toothBrush);

    QPainterPath tooth5;
    tooth5.moveTo(LocalToWorld(535.96431, 599.20922, coord_system));
    tooth5.cubicTo(LocalToWorld(537.30283, 568.86951, coord_system), LocalToWorld(533.84500, 561.61921, coord_system), LocalToWorld(533.84500, 561.61921, coord_system));
    tooth5.cubicTo(LocalToWorld(517.22509, 563.40390, coord_system), LocalToWorld(509.41706, 564.63087, coord_system), LocalToWorld(509.41706, 564.63087, coord_system));
    tooth5.cubicTo(LocalToWorld(511.98255, 584.70862, coord_system), LocalToWorld(511.53638, 607.57494, coord_system), LocalToWorld(511.53638, 607.57494, coord_system));
    tooth5.cubicTo(LocalToWorld(526.26007, 604.34019, coord_system), LocalToWorld(535.96431, 599.20922, coord_system), LocalToWorld(535.96431, 599.20922, coord_system));
    tooth5.closeSubpath();
    scene->addPath(tooth5, toothPen, toothBrush);

    QPainterPath tooth6;
    tooth6.moveTo(LocalToWorld(273.74099, 598.11036, coord_system));
    tooth6.cubicTo(LocalToWorld(272.40247, 567.77065, coord_system), LocalToWorld(275.86030, 560.52035, coord_system), LocalToWorld(275.86030, 560.52035, coord_system));
    tooth6.cubicTo(LocalToWorld(292.48021, 562.30504, coord_system), LocalToWorld(300.28824, 563.53201, coord_system), LocalToWorld(300.28824, 563.53201, coord_system));
    tooth6.cubicTo(LocalToWorld(297.72275, 583.60976, coord_system), LocalToWorld(298.16892, 606.47608, coord_system), LocalToWorld(298.16892, 606.47608, coord_system));
    tooth6.cubicTo(LocalToWorld(283.44523, 603.24133, coord_system), LocalToWorld(273.74099, 598.11036, coord_system), LocalToWorld(273.74099, 598.11036, coord_system));
    tooth6.closeSubpath();
    scene->addPath(tooth6, toothPen, toothBrush);
}

static void DrawFreddysMuzzle(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    if (!scene)
        return;

    QPen muzzlePen(Qt::black);
    muzzlePen.setWidth(BORDER_WIDTH / 2); 
    muzzlePen.setJoinStyle(Qt::RoundJoin);
    muzzlePen.setCapStyle(Qt::RoundCap);
    
    QBrush muzzleBrush(QColor("#b56734"));

    QPainterPath muzzlePath;
    muzzlePath.moveTo(LocalToWorld(403.87351, 564.8418, coord_system));
    muzzlePath.cubicTo(LocalToWorld(561.93624, 566.00402, coord_system), LocalToWorld(570.65293, 544.50285, coord_system), LocalToWorld(570.65293, 544.50285, coord_system));
    muzzlePath.cubicTo(LocalToWorld(618.88532, 515.44721, coord_system), LocalToWorld(596.2219, 473.02595, coord_system), LocalToWorld(596.2219, 473.02595, coord_system));
    muzzlePath.cubicTo(LocalToWorld(578.2074, 413.75243, coord_system), LocalToWorld(505.56828, 417.23911, coord_system), LocalToWorld(505.56828, 417.23911, coord_system));
    muzzlePath.cubicTo(LocalToWorld(269.63642, 415.49577, coord_system), LocalToWorld(281.25868, 419.56356, coord_system), LocalToWorld(281.25868, 419.56356, coord_system));
    muzzlePath.cubicTo(LocalToWorld(189.44283, 442.80808, coord_system), LocalToWorld(209.20067, 506.73051, coord_system), LocalToWorld(209.20067, 506.73051, coord_system));
    muzzlePath.cubicTo(LocalToWorld(221.98515, 563.67958, coord_system), LocalToWorld(317.28768, 563.09846, coord_system), LocalToWorld(317.28768, 563.09846, coord_system));
    muzzlePath.cubicTo(LocalToWorld(391.67014, 566.00403, coord_system), LocalToWorld(403.87351, 564.8418, coord_system), LocalToWorld(403.87351, 564.8418, coord_system));
    muzzlePath.closeSubpath();
    scene->addPath(muzzlePath, muzzlePen, muzzleBrush);

    QPen dividerPen(Qt::black);
    dividerPen.setWidth(BORDER_WIDTH / 2);
    dividerPen.setCapStyle(Qt::RoundCap);
    
    QPainterPath dividerPath;
    dividerPath.moveTo(LocalToWorld(403.2924, 564.8418, coord_system));
    dividerPath.lineTo(LocalToWorld(403.2924 + 1.74334, 564.8418 - 149.34603, coord_system));
    scene->addPath(dividerPath, dividerPen);

    QPen frecklePen(Qt::black);
    frecklePen.setWidth(BORDER_WIDTH / 2);
    QBrush freckleBrush(Qt::black);

    double r = 7.2639122;

    DrawCircle(scene, LocalToWorld(274.55936, 464.06055, coord_system), LocalToWorld(274.55936 + r, 464.06055, coord_system), frecklePen, freckleBrush);
    DrawCircle(scene, LocalToWorld(247.92496, 487.98062, coord_system), LocalToWorld(247.92496 + r, 487.98062, coord_system), frecklePen, freckleBrush);
    DrawCircle(scene, LocalToWorld(244.88145, 460.46494, coord_system), LocalToWorld(244.88145 + r, 460.46494, coord_system), frecklePen, freckleBrush);

    DrawCircle(scene, LocalToWorld(564.33173, 461.26392, coord_system), LocalToWorld(564.33173 + r, 461.26392, coord_system), frecklePen, freckleBrush);
    DrawCircle(scene, LocalToWorld(561.45276, 489.99277, coord_system), LocalToWorld(561.45276 + r, 489.99277, coord_system), frecklePen, freckleBrush);
    DrawCircle(scene, LocalToWorld(533.75226, 466.34314, coord_system), LocalToWorld(533.75226 + r, 466.34314, coord_system), frecklePen, freckleBrush);
}

static void DrawFreddysNose(QGraphicsScene *scene, const CoordSystem &coord_system)
{
    if (!scene)
        return;

    QPen nosePen(Qt::black);
    nosePen.setWidth(BORDER_WIDTH / 2);
    nosePen.setJoinStyle(Qt::RoundJoin);
    nosePen.setCapStyle(Qt::RoundCap);
    
    QBrush noseBrush(QColor(40, 40, 40));

    QPainterPath nosePath;
    
    nosePath.moveTo(LocalToWorld(332.7732, 412.98563, coord_system));

    nosePath.cubicTo(
        LocalToWorld(358.78804, 373.96336, coord_system),
        LocalToWorld(460.67951, 397.8103, coord_system),
        LocalToWorld(460.67951, 397.8103, coord_system)
    );

    nosePath.cubicTo(
        LocalToWorld(498.61782, 412.98563, coord_system),
        LocalToWorld(469.35112, 428.16095, coord_system),
        LocalToWorld(469.35112, 428.16095, coord_system)
    );

    nosePath.cubicTo(
        LocalToWorld(420.57329, 454.1758, coord_system),
        LocalToWorld(363.12384, 436.83256, coord_system),
        LocalToWorld(363.12384, 436.83256, coord_system)
    );

    nosePath.cubicTo(
        LocalToWorld(333.85715, 428.16095, coord_system),
        LocalToWorld(332.7732, 412.98563, coord_system),
        LocalToWorld(332.7732, 412.98563, coord_system)
    );

    nosePath.closeSubpath();
    scene->addPath(nosePath, nosePen, noseBrush);
}

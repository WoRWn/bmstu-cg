#include "graphics.h"
#include "qgraphicsview.h"

#include <QPainter>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <cmath>

#define ORDINARY_POINT_SIZE 2
#define CIRCLE_POINT_SIZE 1
#define MIN_POINTS_CNT 30
#define SCENE_PADDING 5
#define MIN_SCENE_WIDTH 300
#define MIN_SCENE_HEIGHT 300
#define FONT_SIZE 5

static void DrawPoint(QGraphicsScene *scene, const QPointF &point, int point_size);
static void DrawCirclePoint(QGraphicsScene *scene, const QPointF &point);

void DrawOrdinaryPoint(QGraphicsScene *scene, const QPointF &point, size_t ind)
{
    if (!scene)
        return;

    DrawPoint(scene, point, ORDINARY_POINT_SIZE);

    QString coords = QString("%1(%2, %3)").arg(ind).arg(point.x()).arg(point.y());
    QGraphicsTextItem *coords_text = new QGraphicsTextItem(coords);
    coords_text->setDefaultTextColor(Qt::black);

    QFont font = coords_text->font();
    font.setPointSize(FONT_SIZE);
    coords_text->setFont(font);

    coords_text->setPos(point.x(), -point.y() - 3);
    scene->addItem(coords_text);
}

void DrawCircle(QGraphicsScene *scene, QPointF center, QPointF point)
{
    if (!scene)
        return;

    double radius = calc_line_len(center, point);
    double circle_len = 2 * M_PI * radius * 2;
    size_t points_cnt = (circle_len > MIN_POINTS_CNT) ? circle_len : MIN_POINTS_CNT;
    for (size_t t = 0; t < points_cnt; t++)
    {
        double angle = 2 * M_PI * t / points_cnt;
        double x = center.x() + radius * sin(angle);
        double y = center.y() + radius * cos(angle);
        DrawCirclePoint(scene, { x, y });
    }
}

void DrawResult(QGraphicsScene *scene, vector<QPointF> res_points)
{
    if (!scene)
        return;

    RedrawPoints(scene, res_points);

    QPointF center_1 = calc_circle_center(res_points[0], res_points[1], res_points[2]);
    DrawCircle(scene, center_1, res_points[0]);

    QPointF center_2 = calc_circle_center(res_points[0], res_points[1], res_points[3]);
    DrawCircle(scene, center_2, res_points[0]);
}

void RedrawPoints(QGraphicsScene *scene, vector<QPointF> points)
{
    if (!scene)
        return;

    scene->clear();
    for (size_t i = 0; i < points.size(); i++)
        DrawOrdinaryPoint(scene, points[i], i);
}

void ScaleScene(QGraphicsScene *scene, QGraphicsView *view, vector<QPointF> points)
{
    if (!scene || !view || points.empty())
        return;

    QRectF total_bounds = scene->itemsBoundingRect();

    double min_scene_width = MIN_SCENE_WIDTH;
    double min_scene_height = MIN_SCENE_HEIGHT;

    if (total_bounds.width() < min_scene_width)
    {
        double center_x = total_bounds.center().x();
        total_bounds.setLeft(center_x - min_scene_width / 2);
        total_bounds.setRight(center_x + min_scene_width / 2);
    }

    if (total_bounds.height() < min_scene_height)
    {
        double center_y = total_bounds.center().y();
        total_bounds.setTop(center_y - min_scene_height / 2);
        total_bounds.setBottom(center_y + min_scene_height / 2);
    }

    double padding = SCENE_PADDING;
    total_bounds.adjust(-padding, -padding, padding, padding);

    scene->setSceneRect(total_bounds);
    view->resetTransform();
    view->fitInView(total_bounds, Qt::KeepAspectRatio);
}

static void DrawPoint(QGraphicsScene *scene, const QPointF &point, int point_size)
{
    if (!scene)
        return;

    int imgSize = point_size * 2 + 4;
    QImage image(imgSize, imgSize, QImage::Format_ARGB32);
    image.fill(Qt::transparent);

    QPainter painter(&image);

    QPen pen(Qt::black);
    pen.setWidth(point_size);

    painter.setPen(pen);
    painter.drawPoint(imgSize / 2, imgSize / 2);
    painter.end();

    QPixmap pixmap = QPixmap::fromImage(image);

    QGraphicsPixmapItem *pixmapItem = new QGraphicsPixmapItem(pixmap);
    pixmapItem->setPos(point.x() - imgSize / 2, -point.y() - imgSize / 2);

    scene->addItem(pixmapItem);
}

static void DrawCirclePoint(QGraphicsScene *scene, const QPointF &point)
{
    if (!scene)
        return;

    DrawPoint(scene, point, CIRCLE_POINT_SIZE);
}

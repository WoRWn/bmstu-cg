#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geometry.h"
#include <QMouseEvent>
#include <QGraphicsEllipseItem>
#include <chrono>
#include <cmath>
#include <algorithm>
#define POINT_RADIUS 1

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    scene->setSceneRect(0, 0, 800, 600);
    scene->setBackgroundBrush(QBrush(Qt::white));
    ui->graphicsView->viewport()->installEventFilter(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawPixel(int x, int y, const QColor &color)
{
    scene->addEllipse(x - POINT_RADIUS, y - POINT_RADIUS, POINT_RADIUS * 2, POINT_RADIUS * 2,
                      QPen(color, 1), QBrush(color));
}

void MainWindow::drawSegments(const SegmentList &segs, const QColor &color)
{
    for (const auto &seg : segs)
    {
        int x1 = static_cast<int>(seg.p1.x);
        int y1 = static_cast<int>(seg.p1.y);
        int x2 = static_cast<int>(seg.p2.x);
        int y2 = static_cast<int>(seg.p2.y);
        int dx = x2 - x1;
        int dy = y2 - y1;
        int steps = std::max(std::abs(dx), std::abs(dy));
        if (steps == 0)
        {
            drawPixel(x1, y1, color);
            continue;
        }
        for (int i = 0; i <= steps; i++)
        {
            double t = static_cast<double>(i) / steps;
            int x = static_cast<int>(x1 + t * dx);
            int y = static_cast<int>(y1 + t * dy);
            drawPixel(x, y, color);
        }
    }
}

void MainWindow::drawPolygon(const std::vector<QPoint> &poly)
{
    for (const auto &pt : poly)
    {
        drawPixel(pt.x(), pt.y(), Qt::blue);
    }
    if (poly.size() >= 2)
    {
        QPen pen(Qt::blue, 1);
        pen.setCosmetic(true);
        pen.setStyle(Qt::DashLine);
        for (size_t i = 0; i < poly.size(); i++)
        {
            QPoint p1 = poly[i];
            QPoint p2 = poly[(i + 1) % poly.size()];
            scene->addLine(p1.x(), p1.y(), p2.x(), p2.y(), pen);
        }
    }
}

void MainWindow::clearScene()
{
    scene->clear();
    segments.clear();
    clipPolygon.clear();
    polygonDefined = false;
}

void MainWindow::redrawScene()
{
    scene->clear();
    scene->setBackgroundBrush(QBrush(Qt::white));
    if (!clipPolygon.empty())
        drawPolygon(clipPolygon);
    drawSegments(segments, Qt::black);
}

void MainWindow::performClipping()
{
    if (segments.empty())
    {
        ui->logBox->append("Ошибка: нет отрезков для отсечения.");
        ui->timeLabel->setText("—");
        return;
    }
    if (!polygonDefined)
    {
        ui->logBox->append("Ошибка: не определен многоугольник отсекателя.");
        ui->timeLabel->setText("—");
        return;
    }
    auto start = std::chrono::high_resolution_clock::now();
    EdgeList edges = createPolygonEdges(clipPolygon);
    SegmentList clipped = clipSegments(segments, edges);
    auto end = std::chrono::high_resolution_clock::now();
    double time = std::chrono::duration<double>(end - start).count();
    scene->clear();
    scene->setBackgroundBrush(QBrush(Qt::white));
    drawSegments(segments, Qt::green);
    drawSegments(clipped, Qt::red);
    drawPolygon(clipPolygon);
    ui->logBox->append("Отсечение выполнено");
    ui->timeLabel->setText(QString::number(time, 'f', 6));
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->graphicsView->viewport() && event->type() == QEvent::MouseButtonPress)
    {
        QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
        QPoint viewPos = mouseEvent->pos();
        QPointF scenePos = ui->graphicsView->mapToScene(viewPos);
        int x = static_cast<int>(scenePos.x());
        int y = static_cast<int>(scenePos.y());

        if (mouseEvent->button() == Qt::LeftButton)
        {
            if (ui->polygonMode->isChecked())
            {
                clipPolygon.push_back(QPoint(x, y));
                redrawScene();
                ui->logBox->append(QString("Вершина: (%1, %2)").arg(x).arg(y));
            }
            else
            {
                segments.push_back({Point2D(x, y), Point2D(x, y)});
                redrawScene();
            }
        }
        else if (mouseEvent->button() == Qt::RightButton)
        {
            if (ui->polygonMode->isChecked())
            {
                if (clipPolygon.size() >= 3)
                {
                    polygonDefined = true;
                    ui->logBox->append("Многоугольник отсекателя задан");
                    ui->polygonMode->setChecked(false);
                    redrawScene();
                }
                else
                {
                    ui->logBox->append("Многоугольник должен иметь минимум 3 вершины");
                }
            }
            else if (!segments.empty())
            {
                int x = static_cast<int>(scenePos.x());
                int y = static_cast<int>(scenePos.y());
                Point2D p1 = segments.back().p1;
                double dx = x - p1.x;
                double dy = y - p1.y;

                if (mouseEvent->modifiers() & Qt::ControlModifier)
                {
                    if (polygonDefined && clipPolygon.size() >= 2)
                    {
                        double segLen = std::sqrt(dx*dx + dy*dy);
                        if (segLen > 1e-5)
                        {
                            double maxCos = -1.0;
                            double bestUx = 1.0;
                            double bestUy = 0.0;
                            for (size_t i = 0; i < clipPolygon.size(); ++i)
                            {
                                double ex = clipPolygon[(i+1)%clipPolygon.size()].x() - clipPolygon[i].x();
                                double ey = clipPolygon[(i+1)%clipPolygon.size()].y() - clipPolygon[i].y();
                                double elen = std::sqrt(ex*ex + ey*ey);
                                if (elen < 1e-5) continue;
                                double ux = ex / elen;
                                double uy = ey / elen;
                                double cosVal = std::abs(dx*ux + dy*uy) / segLen;
                                if (cosVal > maxCos)
                                {
                                    maxCos = cosVal;
                                    bestUx = ux;
                                    bestUy = uy;
                                }
                            }
                            double proj = dx*bestUx + dy*bestUy;
                            x = static_cast<int>(p1.x + bestUx * proj);
                            y = static_cast<int>(p1.y + bestUy * proj);
                        }
                    }
                }
                else if (mouseEvent->modifiers() & Qt::ShiftModifier)
                {
                    if (std::abs(dx) > std::abs(dy))
                        y = static_cast<int>(p1.y);
                    else
                        x = static_cast<int>(p1.x);
                }
                segments.back().p2 = Point2D(x, y);
                redrawScene();
            }
        }
        return true;
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::on_clipButton_clicked()
{
    performClipping();
}

void MainWindow::on_clearButton_clicked()
{
    clearScene();
    ui->logBox->clear();
    ui->timeLabel->setText("—");
}
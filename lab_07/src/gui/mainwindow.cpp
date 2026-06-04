#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geometry.h"

#include <QMouseEvent>
#include <QPainter>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>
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
        int x1 = seg.p1.x();
        int y1 = seg.p1.y();
        int x2 = seg.p2.x();
        int y2 = seg.p2.y();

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
            double t = (double)i / steps;
            int x = (int)(x1 + t * dx);
            int y = (int)(y1 + t * dy);
            drawPixel(x, y, color);
        }
    }
}

void MainWindow::drawWindowPoints()
{
    if (windowClickCount >= 1)
    {
        drawPixel(windowStart.x(), windowStart.y(), Qt::blue);
    }
    if (windowClickCount >= 2)
    {
        drawPixel(clipWindow.right(), clipWindow.bottom(), Qt::blue);
    }
}

void MainWindow::drawClipWindow()
{
    if (!windowDefined)
        return;

    QPen pen(Qt::blue, 1);
    pen.setCosmetic(true);
    pen.setStyle(Qt::DashLine);

    int x1 = clipWindow.left();
    int y1 = clipWindow.top();
    int x2 = clipWindow.right();
    int y2 = clipWindow.bottom();

    scene->addLine(x1, y1, x2, y1, pen);
    scene->addLine(x2, y1, x2, y2, pen);
    scene->addLine(x2, y2, x1, y2, pen);
    scene->addLine(x1, y2, x1, y1, pen);
}

void MainWindow::clearScene()
{
    scene->clear();
    segments.clear();
    windowDefined = false;
    windowClickCount = 0;
}

void MainWindow::performClipping()
{
    if (segments.empty())
    {
        ui->logBox->append("Ошибка: нет отрезков для отсечения.");
        ui->timeLabel->setText("—");
        return;
    }

    if (!windowDefined)
    {
        ui->logBox->append("Ошибка: не определено окно отсечения.");
        ui->timeLabel->setText("—");
        return;
    }

    auto start = std::chrono::high_resolution_clock::now();

    SegmentList clipped = clipSegments(
        segments,
        clipWindow.left(),
        clipWindow.right(),
        clipWindow.top(),
        clipWindow.bottom()
    );

    auto end = std::chrono::high_resolution_clock::now();
    double time = std::chrono::duration<double>(end - start).count();

    scene->clear();
    scene->setBackgroundBrush(QBrush(Qt::white));

    SegmentList notClipped;
    for (const auto &seg : segments)
    {
        bool found = false;
        for (const auto &clipped_seg : clipped)
        {
            if ((clipped_seg.p1.x() == seg.p1.x() && clipped_seg.p1.y() == seg.p1.y() &&
                 clipped_seg.p2.x() == seg.p2.x() && clipped_seg.p2.y() == seg.p2.y()))
            {
                found = true;
                break;
            }
        }

        if (!found)
        {
            notClipped.push_back(seg);
        }
    }

    drawSegments(notClipped, Qt::green);
    drawSegments(clipped, Qt::red);
    drawClipWindow();
    drawWindowPoints();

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
            if (ui->windowMode->isChecked())
            {
                windowClickCount++;

                if (windowClickCount == 1)
                {
                    windowStart = QPoint(x, y);
                    scene->clear();
                    scene->setBackgroundBrush(QBrush(Qt::white));
                    drawSegments(segments, Qt::black);
                    drawWindowPoints();
                    ui->logBox->append(QString("Первый угол окна: (%1, %2)").arg(x).arg(y));
                }
                else if (windowClickCount == 2)
                {
                    int x1 = std::min(windowStart.x(), x);
                    int y1 = std::min(windowStart.y(), y);
                    int x2 = std::max(windowStart.x(), x);
                    int y2 = std::max(windowStart.y(), y);

                    clipWindow = QRect(x1, y1, x2 - x1, y2 - y1);
                    windowDefined = true;

                    scene->clear();
                    scene->setBackgroundBrush(QBrush(Qt::white));
                    drawClipWindow();
                    drawWindowPoints();
                    drawSegments(segments, Qt::black);

                    ui->logBox->append(QString("Окно отсечения задано"));
                    ui->windowMode->setChecked(false);
                }
            }
            else
            {
                segments.push_back({{x, y}, {x, y}});
                scene->clear();
                scene->setBackgroundBrush(QBrush(Qt::white));
                if (windowDefined)
                    drawClipWindow();
                drawSegments(segments, Qt::black);
            }
        }
        else if (mouseEvent->button() == Qt::RightButton)
        {
            if (!segments.empty() && !ui->windowMode->isChecked())
            {
                int x = static_cast<int>(scenePos.x());
                int y = static_cast<int>(scenePos.y());

                if (mouseEvent->modifiers() & Qt::ShiftModifier)
                {
                    QPoint prev = segments.back().p1;
                    int dx = std::abs(x - prev.x());
                    int dy = std::abs(y - prev.y());

                    if (dx > dy)
                        y = prev.y();
                    else
                        x = prev.x();
                }

                segments.back().p2 = QPoint(x, y);

                scene->clear();
                scene->setBackgroundBrush(QBrush(Qt::white));
                if (windowDefined)
                {
                    drawClipWindow();
                    drawWindowPoints();
                }
                drawSegments(segments, Qt::black);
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
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geometry.h"
#include <QMouseEvent>
#include <QGraphicsEllipseItem>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <limits>
#define POINT_RADIUS 1

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    scene->setSceneRect(0, 0, 800, 600);
    scene->setBackgroundBrush(QBrush(Qt::white));
    ui->graphicsView->viewport()->installEventFilter(this);
    clipperDefined = false;
    subjectDefined = false;
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawPixel(int x, int y, const QColor &color)
{
    scene->addEllipse(x - POINT_RADIUS, y - POINT_RADIUS, POINT_RADIUS * 2, POINT_RADIUS * 2, QPen(color, 1), QBrush(color));
}

void MainWindow::drawPolygon(const Polygon &poly, const QColor &color)
{
    if (poly.empty()) return;
    for (const auto &pt : poly)
        drawPixel(pt.x(), pt.y(), color);
    if (poly.size() >= 2)
    {
        QPen pen(color, 1);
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
    clipperPolygon.clear();
    subjectPolygon.clear();
    clipperDefined = false;
    subjectDefined = false;
}

void MainWindow::redrawScene()
{
    scene->clear();
    scene->setBackgroundBrush(QBrush(Qt::white));
    if (!clipperPolygon.empty())
        drawPolygon(clipperPolygon, Qt::blue);
    if (!subjectPolygon.empty())
        drawPolygon(subjectPolygon, Qt::black);
}

void MainWindow::performClipping()
{
    if (!clipperDefined)
    {
        ui->logBox->append("Ошибка: не определен многоугольник-отсекатель.");
        ui->timeLabel->setText("—");
        return;
    }
    if (!subjectDefined)
    {
        ui->logBox->append("Ошибка: не определен отсекаемый многоугольник.");
        ui->timeLabel->setText("—");
        return;
    }
    auto start = std::chrono::high_resolution_clock::now();
    EdgeList edges = createPolygonEdges(clipperPolygon);
    Polygon clippedPoly = clipPolygonSutherlandHodgman(subjectPolygon, edges);
    auto end = std::chrono::high_resolution_clock::now();
    double time = std::chrono::duration<double>(end - start).count();
    
    scene->clear();
    scene->setBackgroundBrush(QBrush(Qt::white));
    drawPolygon(clipperPolygon, Qt::blue);
    drawPolygon(subjectPolygon, Qt::green);
    drawPolygon(clippedPoly, Qt::red);
    
    ui->logBox->append("Отсечение выполнено");
    ui->timeLabel->setText(QString::number(time, 'f', 6));
}

QPoint MainWindow::snapToClipperEdge(const QPoint &mousePos) const
{
    if (clipperPolygon.size() < 2) return mousePos;
    double minDist = std::numeric_limits<double>::max();
    QPoint bestPoint = mousePos;
    for (size_t i = 0; i < clipperPolygon.size(); ++i)
    {
        QPoint p1 = clipperPolygon[i];
        QPoint p2 = clipperPolygon[(i + 1) % clipperPolygon.size()];
        double dx = p2.x() - p1.x();
        double dy = p2.y() - p1.y();
        double lenSq = dx * dx + dy * dy;
        if (lenSq < 1e-5) continue;
        double t = ((mousePos.x() - p1.x()) * dx + (mousePos.y() - p1.y()) * dy) / lenSq;
        t = std::clamp(t, 0.0, 1.0);
        QPoint proj(static_cast<int>(p1.x() + t * dx), static_cast<int>(p1.y() + t * dy));
        double dist = std::hypot(mousePos.x() - proj.x(), mousePos.y() - proj.y());
        if (dist < minDist)
        {
            minDist = dist;
            bestPoint = proj;
        }
    }
    return bestPoint;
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
        QPoint pos(x, y);
        
        if (mouseEvent->button() == Qt::LeftButton)
        {
            if (!clipperDefined)
            {
                clipperPolygon.push_back(pos);
                redrawScene();
                ui->logBox->append(QString("Отсекатель: (%1, %2)").arg(x).arg(y));
            }
            else if (!subjectDefined)
            {
                QPoint finalPos = pos;
                if (mouseEvent->modifiers() & (Qt::ControlModifier | Qt::ShiftModifier))
                    finalPos = snapToClipperEdge(pos);
                subjectPolygon.push_back(finalPos);
                redrawScene();
                ui->logBox->append(QString("Отсекаемый: (%1, %2)").arg(finalPos.x()).arg(finalPos.y()));
            }
        }
        else if (mouseEvent->button() == Qt::RightButton)
        {
            if (!clipperDefined)
            {
                if (clipperPolygon.size() >= 3)
                {
                    if (isConvex(clipperPolygon))
                    {
                        clipperDefined = true;
                        ui->logBox->append("Многоугольник-отсекатель задан и является выпуклым");
                    }
                    else
                    {
                        ui->logBox->append("Ошибка: отсекатель не является выпуклым. Попробуйте снова.");
                        clipperPolygon.clear();
                        redrawScene();
                    }
                }
                else
                    ui->logBox->append("Многоугольник должен иметь минимум 3 вершины");
            }
            else if (!subjectDefined)
            {
                if (subjectPolygon.size() >= 3)
                {
                    subjectDefined = true;
                    ui->logBox->append("Отсекаемый многоугольник задан");
                }
                else
                    ui->logBox->append("Многоугольник должен иметь минимум 3 вершины");
            }
            redrawScene();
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
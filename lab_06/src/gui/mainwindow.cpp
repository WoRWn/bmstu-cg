#include "mainwindow.h"
#include "geometry.h"
#include "ui_mainwindow.h"

#include <QMouseEvent>
#include <QPainter>
#include <QColorDialog>
#include <QGraphicsPixmapItem>
#include <QGraphicsEllipseItem>
#include <cmath>
#include <chrono>
#include <algorithm>

#define POINT_SIZE 4.0
#define DASH_SIZE 4

static void drawEdgesToImage(QImage &image, const std::vector<Polygon> &polys, const QColor &color)
{
    int width = image.width();
    int height = image.height();

    for (const auto &poly : polys)
    {
        for (size_t i = 0; i < poly.size(); i++)
        {
            QPoint p1 = poly[i];
            QPoint p2 = poly[(i + 1) % poly.size()];
            int steps = std::max(std::abs(p2.x() - p1.x()), std::abs(p2.y() - p1.y()));
            for (int s = 0; s <= steps; s++)
            {
                double t = (steps == 0) ? 0.0 : (double)s / steps;
                int x = (int)std::round(p1.x() + t * (p2.x() - p1.x()));
                int y = (int)std::round(p1.y() + t * (p2.y() - p1.y()));
                if (x >= 0 && x < width && y >= 0 && y < height)
                    image.setPixelColor(x, y, color);
            }
        }
    }
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    scene->setSceneRect(0, 0, 800, 600);

    QPixmap whitePixmap(800, 600);
    whitePixmap.fill(Qt::white);
    canvasItem = scene->addPixmap(whitePixmap);

    ui->graphicsView->viewport()->installEventFilter(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::drawPolygonOnScene(const Polygon &poly, Qt::PenStyle style)
{
    QPen pen(Qt::black, 2);
    pen.setStyle(style);
    pen.setCosmetic(true);
    if (style == Qt::DashLine)
        pen.setDashPattern({DASH_SIZE, DASH_SIZE});
    for (size_t i = 0; i < poly.size(); i++)
    {
        QPoint p1 = poly[i];
        QPoint p2 = poly[(i + 1) % poly.size()];
        scene->addLine(p1.x(), p1.y(), p2.x(), p2.y(), pen);
    }
    for (const auto &pt : poly)
        scene->addEllipse(pt.x() - POINT_SIZE / 2, pt.y() - POINT_SIZE / 2,
                          POINT_SIZE, POINT_SIZE, QPen(Qt::black), QBrush(Qt::black));
}

void MainWindow::drawSeedPoint()
{
    if (seedItem)
        scene->removeItem(seedItem);

    seedItem = scene->addEllipse(seedPoint.x() - POINT_SIZE, seedPoint.y() - POINT_SIZE, POINT_SIZE * 2, POINT_SIZE * 2,
                      QPen(Qt::blue, 2), QBrush(Qt::blue));
}

void MainWindow::closeCurrentPolygon()
{
    if (current.size() < 3)
    {
        current.clear();
        return;
    }

    QPoint p1 = current.back();
    QPoint p2 = current.front();

    QPen closePen(Qt::black, 2);
    if (!ui->boundaryRadio->isChecked())
    {
        closePen.setStyle(Qt::DashLine);
        closePen.setCosmetic(true);
        closePen.setDashPattern({DASH_SIZE, DASH_SIZE});
    }
    closePen.setCosmetic(true);
    scene->addLine(p1.x(), p1.y(), p2.x(), p2.y(), closePen);

    if (ui->boundaryRadio->isChecked())
    {
        boundary = current;
        drawPolygonOnScene(boundary, Qt::SolidLine);
    }
    else
    {
        holes.push_back(current);
        drawPolygonOnScene(current, Qt::DashLine);
    }

    current.clear();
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
        
        if (mouseEvent->button() == Qt::RightButton)
            closeCurrentPolygon();

        else if (mouseEvent->button() == Qt::LeftButton)
        {
            if (ui->seedMode->isChecked())
            {
                seedPoint = QPoint(x, y);
                hasSeed = true;
                drawSeedPoint();
                return true;
            }

            if (mouseEvent->modifiers() & Qt::ShiftModifier && !current.empty())
            {
                QPoint prev = current.back();
                int dx = std::abs(x - prev.x());
                int dy = std::abs(y - prev.y());

                if (dx > dy)
                    y = prev.y();
                else
                    x = prev.x();
            }

            current.push_back({x, y});

            scene->addEllipse(x - POINT_SIZE / 2, y - POINT_SIZE / 2,
                              POINT_SIZE, POINT_SIZE, QPen(Qt::black), QBrush(Qt::black));

            if (current.size() > 1)
            {
                QPoint p1 = current[current.size() - 2];
                QPoint p2 = current[current.size() - 1];

                QPen linePen(Qt::black);
                if (!ui->boundaryRadio->isChecked())
                {
                    linePen.setStyle(Qt::DashLine);
                    linePen.setCosmetic(true);
                    linePen.setDashPattern({DASH_SIZE, DASH_SIZE});
                }
                scene->addLine(p1.x(), p1.y(), p2.x(), p2.y(), linePen);
            }
        }
        return true;
    }

    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::on_fillButton_clicked()
{
    if (current.size() > 2)
        closeCurrentPolygon();

    if (boundary.empty())
    {
        ui->logBox->append("Ошибка: нет контура для заливки.");
        ui->timeLabel->setText("—");
        return;
    }

    if (!hasSeed)
    {
        ui->logBox->append("Ошибка: нет затравочной точки.");
        ui->timeLabel->setText("—");
        return;
    }

    int width = static_cast<int>(scene->sceneRect().width());
    int height = static_cast<int>(scene->sceneRect().height());

    QImage img(width, height, QImage::Format_ARGB32);
    img.fill(Qt::white);

    QColor boundaryColor = Qt::black;

    std::vector<Polygon> allPolys;
    allPolys.push_back(boundary);
    for (const auto &h : holes)
        allPolys.push_back(h);

    drawEdgesToImage(img, allPolys, boundaryColor);

    bool delay = ui->delayCheck->isChecked();

    auto start = std::chrono::high_resolution_clock::now();

    SeedFillScanline(img, seedPoint, fillColor, boundaryColor, delay, scene, canvasItem);

    auto end = std::chrono::high_resolution_clock::now();

    if (delay)
        ui->timeLabel->setText("—");
    else
    {
        double time = std::chrono::duration<double>(end - start).count();
        ui->timeLabel->setText(QString::number(time));
    }

    QPixmap finalPixmap = QPixmap::fromImage(img);
    if (canvasItem)
        canvasItem->setPixmap(finalPixmap);
    else
        canvasItem = scene->addPixmap(finalPixmap);

    drawPolygonOnScene(boundary, Qt::SolidLine);
    for (const auto &h : holes)
        drawPolygonOnScene(h, Qt::DashLine);
    drawSeedPoint();
}

void MainWindow::on_colorButton_clicked()
{
    fillColor = QColorDialog::getColor();
}

void MainWindow::on_clearButton_clicked()
{
    boundary.clear();
    holes.clear();
    current.clear();
    hasSeed = false;
    seedItem = nullptr;
    scene->clear();

    QPixmap whitePixmap(800, 600);
    whitePixmap.fill(Qt::white);
    canvasItem = scene->addPixmap(whitePixmap);
    scene->setSceneRect(0, 0, 800, 600);
}

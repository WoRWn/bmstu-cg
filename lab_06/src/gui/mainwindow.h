#pragma once

#include <QMainWindow>
#include <QGraphicsScene>
#include <QColor>
#include <QPoint>
#include <vector>

struct Point {
    int x, y;
};

using Polygon = std::vector<QPoint>;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void on_fillButton_clicked();
    void on_colorButton_clicked();
    void on_clearButton_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    QGraphicsPixmapItem *canvasItem = nullptr;
    QGraphicsEllipseItem *seedItem = nullptr;

    Polygon boundary;
    std::vector<Polygon> holes;
    Polygon current;

    QPoint seedPoint;
    bool hasSeed = false;

    QColor fillColor = Qt::red;

    void drawPolygonOnScene(const Polygon &poly, Qt::PenStyle style = Qt::SolidLine);
    void closeCurrentPolygon();
    void drawSeedPoint();
};

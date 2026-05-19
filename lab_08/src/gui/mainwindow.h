#pragma once

#include <QMainWindow>
#include <QGraphicsScene>
#include <QColor>
#include <QPoint>
#include <vector>
#include "geometry.h"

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
    void on_clipButton_clicked();
    void on_clearButton_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;

    SegmentList segments;
    std::vector<QPoint> clipPolygon;
    bool polygonDefined = false;

    void drawSegments(const SegmentList &segs, const QColor &color);
    void drawPolygon(const std::vector<QPoint> &poly);
    void clearScene();
    void performClipping();
    void drawPixel(int x, int y, const QColor &color);
    void redrawScene();
};

#pragma once
#include <QMainWindow>
#include <QGraphicsScene>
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
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void on_clipButton_clicked();
    void on_clearButton_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    std::vector<QPoint> clipperPolygon;
    std::vector<QPoint> subjectPolygon;
    bool clipperDefined;
    bool subjectDefined;

    void drawPixel(int x, int y, const QColor &color);
    void drawPolygon(const std::vector<QPoint> &poly, const QColor &color);
    void redrawScene();
    void clearScene();
    void performClipping();
    QPoint snapToClipperEdge(const QPoint &mousePos) const;
};
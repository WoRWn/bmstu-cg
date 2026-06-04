#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include "geometry.h"
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSurfaceChanged(int index);
    void onRotateXChanged(int value);
    void onRotateYChanged(int value);
    void onRotateZChanged(int value);
    void onResetRotation();
    void onScaleChanged(double value);
    void onStepChanged(double value);
    void onLimitsChanged(double value);
    void updateRotationLabels();
    void updatePlot();

private:
    Ui::MainWindow *ui;
    std::unique_ptr<FloatingHorizon> horizon;
    QSize lastCanvasSize;
    double rotationX;
    double rotationY;
    double rotationZ;
    double currentScale;
    QTimer renderTimer;

    void setupConnections();
    void resizeEvent(QResizeEvent *event) override;
};

#endif
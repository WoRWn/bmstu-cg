#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QResizeEvent>
#include <QMessageBox>
#include "surfaces.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow), rotationX(30), rotationY(45), rotationZ(0), currentScale(20.0)
{
    ui->setupUi(this);
    setupConnections();

    const auto& surfaces = SurfaceManager::instance().getSurfaces();
    for (const auto& surface : surfaces)
        ui->surfaceComboBox->addItem(surface.name);

    ui->xMinSpin->setValue(-3.0);
    ui->xMaxSpin->setValue(3.0);
    ui->zMinSpin->setValue(-3.0);
    ui->zMaxSpin->setValue(3.0);
    ui->xStepSpin->setValue(0.1);
    ui->zStepSpin->setValue(0.1);

    ui->rotateXSlider->setValue(static_cast<int>(rotationX));
    ui->rotateYSlider->setValue(static_cast<int>(rotationY));
    ui->rotateZSlider->setValue(static_cast<int>(rotationZ));

    updateRotationLabels();
    lastCanvasSize = ui->graphicsLabel->size();
    renderTimer.setSingleShot(true);
    connect(&renderTimer, &QTimer::timeout, this, &MainWindow::updatePlot);
    updatePlot();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupConnections()
{
    connect(ui->surfaceComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSurfaceChanged);
    connect(ui->rotateXSlider, &QSlider::valueChanged, this, &MainWindow::onRotateXChanged);
    connect(ui->rotateYSlider, &QSlider::valueChanged, this, &MainWindow::onRotateYChanged);
    connect(ui->rotateZSlider, &QSlider::valueChanged, this, &MainWindow::onRotateZChanged);
    connect(ui->resetButton, &QPushButton::clicked, this, &MainWindow::onResetRotation);
    connect(ui->scaleSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onScaleChanged);
    connect(ui->xStepSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onStepChanged);
    connect(ui->zStepSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onStepChanged);
    connect(ui->xMinSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onLimitsChanged);
    connect(ui->xMaxSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onLimitsChanged);
    connect(ui->zMinSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onLimitsChanged);
    connect(ui->zMaxSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::onLimitsChanged);
}

void MainWindow::onSurfaceChanged(int index)
{
    const auto& surface = SurfaceManager::instance().getSurface(ui->surfaceComboBox->currentIndex());
    ui->xMinSpin->setValue(surface.xMin);
    ui->xMaxSpin->setValue(surface.xMax);
    ui->zMinSpin->setValue(surface.zMin);
    ui->zMaxSpin->setValue(surface.zMax);
    updatePlot();
}

void MainWindow::onRotateXChanged(int value) { rotationX = value; updateRotationLabels(); renderTimer.start(100); }

void MainWindow::onRotateYChanged(int value) { rotationY = value; updateRotationLabels(); renderTimer.start(100); }

void MainWindow::onRotateZChanged(int value) { rotationZ = value; updateRotationLabels(); renderTimer.start(100); }

void MainWindow::onScaleChanged(double value) { currentScale = value; renderTimer.start(100); }

void MainWindow::onStepChanged(double value) { renderTimer.start(100); }

void MainWindow::onLimitsChanged(double value) { renderTimer.start(100); }

void MainWindow::onResetRotation()
{
    rotationX = 30;
    rotationY = 45;
    rotationZ = 0;

    ui->rotateXSlider->setValue(static_cast<int>(rotationX));
    ui->rotateYSlider->setValue(static_cast<int>(rotationY));
    ui->rotateZSlider->setValue(static_cast<int>(rotationZ));

    updateRotationLabels();
    updatePlot();
}

void MainWindow::updateRotationLabels()
{
    ui->rotateXLabel->setText(QString("X: %1°").arg(rotationX, 3, 'f', 0));
    ui->rotateYLabel->setText(QString("Y: %1°").arg(rotationY, 3, 'f', 0));
    ui->rotateZLabel->setText(QString("Z: %1°").arg(rotationZ, 3, 'f', 0));
}

void MainWindow::updatePlot()
{
    try
    {
        int width = ui->graphicsLabel->width();
        int height = ui->graphicsLabel->height();
        if (width < 50 || height < 50)
            return;

        if (!horizon || ui->graphicsLabel->width() != horizon->getImage().width() || ui->graphicsLabel->height() != horizon->getImage().height())
            horizon = std::make_unique<FloatingHorizon>(width, height);

        int surfaceIndex = ui->surfaceComboBox->currentIndex();
        const auto& surface = SurfaceManager::instance().getSurface(surfaceIndex);

        double xMin = ui->xMinSpin->value();
        double xMax = ui->xMaxSpin->value();
        double zMin = ui->zMinSpin->value();
        double zMax = ui->zMaxSpin->value();
        double xStep = ui->xStepSpin->value();
        double zStep = ui->zStepSpin->value();

        if (xMin >= xMax || zMin >= zMax)
            return;
        if (xStep <= 0 || zStep <= 0)
            return;

        QMatrix4x4 transform;
        transform.setToIdentity();
        transform.rotate(rotationX, 1, 0, 0);
        transform.rotate(rotationY, 0, 1, 0);
        transform.rotate(rotationZ, 0, 0, 1);
        double s = currentScale / 20.0;
        transform.scale(s, s, s);

        horizon->drawSurface(surface.functions, xMin, xMax, xStep, zMin, zMax, zStep, transform, currentScale);
        ui->graphicsLabel->setPixmap(QPixmap::fromImage(horizon->getImage()));
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(this, "Ошибка", QString("Произошла ошибка: %1").arg(e.what()));
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    QSize newSize = ui->graphicsLabel->size();
    if (newSize != lastCanvasSize && newSize.width() > 50 && newSize.height() > 50)
    {
        lastCanvasSize = newSize;
        updatePlot();
    }
}
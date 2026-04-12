#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPointF>
#include <QWidget>
#include <vector>
#include "graphics.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

typedef enum
{
    OK,
    EMPTY_INPUT,
    INVALID_INPUT
} ExitCode;

class MainWindow : public QMainWindow
{
    Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  private slots:
    void on_PointReflectionButton_clicked();

    void on_LineReflectionButton_clicked();

    void on_RotationButton_clicked();

    void on_ScalingButton_clicked();

    void on_ShiftingButton_clicked();

    ExitCode ParsePointReflectionEntry(QPointF &point);

    ExitCode ParseLineReflectionEntry(QLineF &line);

    ExitCode ParseRotationEntry(QPointF &point, double &rotating_angle);

    ExitCode ParseScalingEntry(QPointF &point, double &scaling_coeff);

    ExitCode ParseShiftingEntry(QPointF &shift);
    
    bool ReadDouble(double &value, const QString entry);

  private:
    Ui::MainWindow *ui;
    CoordSystem coord_system;
    QGraphicsScene *scene;
};

#endif // MAINWINDOW_H

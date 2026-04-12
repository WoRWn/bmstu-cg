#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geometry.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    scene->setBackgroundBrush(Qt::white);
    ui->Scene->setScene(scene);

    coord_system.O = QPointF(0, 0);
    coord_system.X = QPointF(1, 0);
    coord_system.Y = QPointF(0, 1);

    DrawFreddy(scene, coord_system);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_PointReflectionButton_clicked()
{
    QPointF point;
    ExitCode exit_code = ParsePointReflectionEntry(point);
    if (exit_code != OK)
        ui->LogField->append(QString("Некорретный ввод"));
    else
    {
        PointReflectByPoint(coord_system.O, point);
        PointReflectByPoint(coord_system.X, point);
        PointReflectByPoint(coord_system.Y, point);

        DrawFreddy(scene, coord_system);

        ui->LogField->append(QString("Отражение относительно точки (%1, %2)").arg(point.x()).arg(point.y()));
    }
}


void MainWindow::on_LineReflectionButton_clicked()
{
    QLineF line;
    ExitCode exit_code = ParseLineReflectionEntry(line);
    if (exit_code != OK)
        ui->LogField->append(QString("Некорретный ввод"));
    else
    {
        PointReflectByLine(coord_system.O, line);
        PointReflectByLine(coord_system.X, line);
        PointReflectByLine(coord_system.Y, line);

        DrawFreddy(scene, coord_system);

        ui->LogField->append(QString("Отражение относительно линии (%1, %2), (%3, %4)").arg(line.x1()).arg(line.y1()).arg(line.x2()).arg(line.y2()));
    }
}


void MainWindow::on_RotationButton_clicked()
{
    QPointF point;
    double angle;
    ExitCode exit_code = ParseRotationEntry(point, angle);
    if (exit_code != OK)
        ui->LogField->append(QString("Некорретный ввод"));
    else
    {
        PointRotate(coord_system.O, point, angle);
        PointRotate(coord_system.X, point, angle);
        PointRotate(coord_system.Y, point, angle);

        DrawFreddy(scene, coord_system);

        ui->LogField->append(QString("Вращение вокруг точки (%1, %2) на угол %3").arg(point.x()).arg(point.y()).arg(angle));
    }
}


void MainWindow::on_ScalingButton_clicked()
{
    QPointF point;
    double scaling_coeff;
    ExitCode exit_code = ParseScalingEntry(point, scaling_coeff);
    if (exit_code != OK)
        ui->LogField->append(QString("Некорретный ввод"));
    else
    {
        PointScale(coord_system.O, point, scaling_coeff);
        PointScale(coord_system.X, point, scaling_coeff);
        PointScale(coord_system.Y, point, scaling_coeff);

        DrawFreddy(scene, coord_system);

        ui->LogField->append(QString("Маcштабирование относительно точки (%1, %2) в %3 раз").arg(point.x()).arg(point.y()).arg(scaling_coeff));
    }
}


void MainWindow::on_ShiftingButton_clicked()
{
    QPointF shift;
    ExitCode exit_code = ParseShiftingEntry(shift);
    if (exit_code != OK)
        ui->LogField->append(QString("Некорретный ввод"));
    else
    {   
        PointShift(coord_system.O, shift);
        PointShift(coord_system.X, shift);
        PointShift(coord_system.Y, shift);

        DrawFreddy(scene, coord_system);

        ui->LogField->append(QString("Сдвиг на (%1, %2)").arg(shift.x()).arg(shift.y()));
    }
}

ExitCode MainWindow::ParsePointReflectionEntry(QPointF &point)
{
    ExitCode exit_code = OK;
    QString x = ui->PointReflectionXEntry->text();
    QString y = ui->PointReflectionYEntry->text();

    if (x.isEmpty() || y.isEmpty())
        exit_code = EMPTY_INPUT;
    else
    {
        double x_val, y_val;
        if (ReadDouble(x_val, x) && ReadDouble(y_val, y))
            point = { x_val, -y_val };
        else
            exit_code = INVALID_INPUT;
    }
    return exit_code;
}

ExitCode MainWindow::ParseLineReflectionEntry(QLineF &line)
{
    ExitCode exit_code = OK;
    QString x1 = ui->LineReflectionX1Entry->text();
    QString y1 = ui->LineReflectionY1Entry->text();
    QString x2 = ui->LineReflectionX2Entry->text();
    QString y2 = ui->LineReflectionY2Entry->text();

    if (x1.isEmpty() || y1.isEmpty() || x2.isEmpty() || y2.isEmpty())
        exit_code = EMPTY_INPUT;
    else
    {
        double x1_val, y1_val, x2_val, y2_val;
        QPointF p1;
        if (ReadDouble(x1_val, x1) && ReadDouble(y1_val, y1) && ReadDouble(x2_val, x2) && ReadDouble(y2_val, y2))
            line.setLine(x1_val, -y1_val, x2_val, -y2_val);
        else
            exit_code = INVALID_INPUT;
    }
    return exit_code;
}

ExitCode MainWindow::ParseRotationEntry(QPointF &point, double &rotating_angle)
{
    ExitCode exit_code = OK;
    QString x = ui->RotationCenterXEntry->text();
    QString y = ui->RotationCenterYEntry->text();
    QString angle = ui->RotationAngleEntry->text();

    if (x.isEmpty() || y.isEmpty() || angle.isEmpty())
        exit_code = EMPTY_INPUT;
    else
    {
        double x_val, y_val, angle_val;
        if (ReadDouble(x_val, x) && ReadDouble(y_val, y) && ReadDouble(angle_val, angle))
        {
            point = { x_val, -y_val };
            rotating_angle = angle_val;
        }
        else
            exit_code = INVALID_INPUT;
    }
    return exit_code;
}

ExitCode MainWindow::ParseScalingEntry(QPointF &point, double &scaling_coeff)
{
    ExitCode exit_code = OK;
    QString x = ui->ScalingCenterXEntry->text();
    QString y = ui->ScalingCenterYEntry->text();
    QString coeff = ui->ScalingCoeffEntry->text();

    if (x.isEmpty() || y.isEmpty() || coeff.isEmpty())
        exit_code = EMPTY_INPUT;
    else
    {
        double x_val, y_val, coeff_val;
        if (ReadDouble(x_val, x) && ReadDouble(y_val, y) && ReadDouble(coeff_val, coeff))
        {
            point = { x_val, -y_val };
            scaling_coeff = coeff_val;
        }
        else
            exit_code = INVALID_INPUT;
    }
    return exit_code;
}

ExitCode MainWindow::ParseShiftingEntry(QPointF &shift)
{
    ExitCode exit_code = OK;
    QString dx = ui->ShiftingDxEntry->text();
    QString dy = ui->ShiftingDyEntry->text();

    if (dx.isEmpty() || dy.isEmpty())
        exit_code = EMPTY_INPUT;
    else
    {
        double dx_val, dy_val;
        if (ReadDouble(dx_val, dx) && ReadDouble(dy_val, dy))
            shift = { dx_val, -dy_val };
        else
            exit_code = INVALID_INPUT;
    }
    return exit_code;
}

bool MainWindow::ReadDouble(double &value, const QString entry)
{
    bool is_valid = 0;
    value = entry.toDouble(&is_valid);
    return is_valid;
}

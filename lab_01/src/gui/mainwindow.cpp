#include "mainwindow.h"
#include "QMessageBox"
#include <QGraphicsEllipseItem>

#include "table_op.h"
#include "graphics.h"

#define RES_POINTS_CNT 4

#define INFO "Компьютерная графика ЛР1\nАвтор: Гаев Дмитрий ИУ7-44Б\nЗадание: Найти четыре точки из вводимого множества точек на плоскости, образующие две пересекающиеся окружности с максимальной площадью пересечения."

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    scene->setBackgroundBrush(Qt::white);
    ui->Scene->setScene(scene);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_AddPointButton_clicked()
{
    QPointF point = point_init();
    exit_t exit_code = ParsePointFields(point);
    if (exit_code == OK)
    {
        if (!is_point_unique(points, point))
            exit_code = DUPLICATE_POINT;
        else
        {
            TableAppendPoint(ui->PointsTable, point);

            size_t ind = points.size();
            points.push_back(point);

            DrawOrdinaryPoint(scene, point, ind);
            ScaleScene(scene, ui->Scene, points);

            ClearPointFields();
            ui->LogField->append(QString("Добавлена точка %1(%2, %3)")
                                     .arg(ind)
                                     .arg(point.x())
                                     .arg(point.y()));
        }
    }

    if (exit_code != OK)
        PrintErrors(exit_code);
}

void MainWindow::on_DeletePointButton_clicked()
{
    exit_t exit_code = OK;
    int cur_row = ui->PointsTable->currentRow();
    if (cur_row < 0)
        exit_code = POINT_NOT_SELECTED;
    else
    {
        QPointF point = TableGetPoint(ui->PointsTable, cur_row);
        TableDeletePoint(ui->PointsTable, cur_row);

        size_t ind = cur_row;
        points.erase(points.begin() + cur_row);

        RedrawPoints(scene, points);
        ScaleScene(scene, ui->Scene, points);

        ui->LogField->append(QString("Удалена точка %1(%2, %3)").arg(ind).arg(point.x()).arg(point.y()));
    }

    if (exit_code != OK)
        PrintErrors(exit_code);
}

void MainWindow::on_DeleteAllPointsButton_clicked()
{
    exit_t exit_code = OK;
    size_t rows = ui->PointsTable->rowCount();
    if (rows == 0)
        exit_code = EMPTY_TABLE;
    else
    {
        TableClear(ui->PointsTable, rows);

        points.clear();

        RedrawPoints(scene, points);
        ScaleScene(scene, ui->Scene, points);

        ui->LogField->append(QString("Удалены все точки."));
    }

    if (exit_code != OK)
        PrintErrors(exit_code);
}

void MainWindow::on_ChangePointButton_clicked()
{
    exit_t exit_code = OK;
    int cur_row = ui->PointsTable->currentRow();
    if (cur_row < 0)
        exit_code = POINT_NOT_SELECTED;
    else
    {
        QPointF old_point = TableGetPoint(ui->PointsTable, cur_row);

        QPointF new_point = point_init();
        exit_code = ParsePointFields(new_point);
        if (exit_code == OK)
        {
            if (!is_point_unique(points, new_point))
                exit_code = DUPLICATE_POINT;
            else
            {
                TableChangePoint(ui->PointsTable, new_point, cur_row);

                size_t ind = cur_row;
                points[cur_row] = new_point;

                RedrawPoints(scene, points);
                ScaleScene(scene, ui->Scene, points);

                ui->LogField->append(QString("Изменена точка %1(%2, %3) -> (%4, %5)")
                                         .arg(ind).arg(old_point.x()).arg(old_point.y())
                                         .arg(new_point.x()).arg(new_point.y()));
            }
        }
    }

    if (exit_code != OK)
        PrintErrors(exit_code);
}

void MainWindow::on_ResultButton_clicked()
{
    exit_t exit_code = OK;
    if (points.size() < RES_POINTS_CNT)
        exit_code = NOT_ENOUGH_POINTS;
    else
    {
        vector<QPointF> res_points = max_circle_intersection_area(points);
        if (res_points.empty())
            exit_code = INVALID_CIRCLE_POINTS;
        else
        {
            DrawResult(scene, res_points);

            ScaleScene(scene, ui->Scene, res_points);

            QString result = QString("Искомые точки: ");
            for (size_t i = 0; i < res_points.size(); i++)
            {
                auto iter = std::find(points.begin(), points.end(), res_points[i]);
                size_t ind = std::distance(points.begin(), iter);
                result += QString("%1(%2, %3) ").arg(ind).arg(res_points[i].x()).arg(res_points[i].y());

            }
            ui->LogField->append(result);
        }
    }

    if (exit_code != OK)
        PrintErrors(exit_code);
}

void MainWindow::on_InfoAction_triggered()
{
    QMessageBox::about(this, "О программе", INFO);
}

exit_t MainWindow::ParsePointFields(QPointF &point)
{
    exit_t exit_code = OK;
    QString x = ui->EntryFieldX->text();
    QString y = ui->EntryFieldY->text();

    if (x.isEmpty() || y.isEmpty())
        exit_code = EMPTY_ENTRY_FIELD;
    else
    {
        bool is_x_valid = 0;
        double value_x = x.toDouble(&is_x_valid);
        if (!is_x_valid)
            exit_code = INVALID_X;
        else
        {
            bool is_y_valid = 0;
            double value_y = y.toDouble(&is_y_valid);
            if (!is_y_valid)
                exit_code = INVALID_Y;
            else
                point = { value_x, value_y };
        }
    }
    return exit_code;
}

void MainWindow::ClearPointFields(void)
{
    ui->EntryFieldX->clear();
    ui->EntryFieldY->clear();
}

void MainWindow::PrintErrors(exit_t exit_code)
{
    switch (exit_code)
    {
        case EMPTY_ENTRY_FIELD:
            QMessageBox::critical(this, "Ошибка", "Пустое поле.");
            break;
        case INVALID_X:
            QMessageBox::critical(this, "Ошибка", "Некорректное значение X.");
            break;
        case INVALID_Y:
            QMessageBox::critical(this, "Ошибка", "Некорректное значение Y.");
            break;
        case DUPLICATE_POINT:
            QMessageBox::critical(this, "Ошибка", "Точка уже существует.");
            break;
        case POINT_NOT_SELECTED:
            QMessageBox::critical(this, "Ошибка", "Не выделена точка в таблице.");
            break;
        case EMPTY_TABLE:
            QMessageBox::critical(this, "Ошибка", "Пустая таблица.");
            break;
        case NOT_ENOUGH_POINTS:
            QMessageBox::critical(this, "Ошибка", "Недостаточное количество точек для решения задачи.");
            break;
        case INVALID_CIRCLE_POINTS:
            QMessageBox::critical(this, "Ошибка", "Некорректные точки для построения окружностей.");
            break;
        default:
            break;
    }
}

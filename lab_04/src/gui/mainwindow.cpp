#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "geometry.h"

#include <QColorDialog>
#include <QGraphicsPixmapItem>
#include <QPainter>
#include <chrono>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);

    ui->resultTable->setRowCount(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_canonicalColorBtn_clicked()
{
    canonicalColor = QColorDialog::getColor();
}

void MainWindow::on_paramColorBtn_clicked()
{
    paramColor = QColorDialog::getColor();
}

double MainWindow::measureCanonical(QPainter &painter, const QPoint &center, int a, int b, int measure_cnt)
{
    auto start = std::chrono::high_resolution_clock::now();

    for(int i = 0; i < measure_cnt; i++)
        DrawEllipseCanonical(painter, center, a, b);

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count() / measure_cnt;
}

double MainWindow::measureParam(QPainter &painter, const QPoint &center, int a, int b, int points, int measure_cnt)
{
    auto start = std::chrono::high_resolution_clock::now();

    for(int i = 0; i < measure_cnt; i++)
        DrawEllipseParametric(painter, center, a, b,points);

    auto end = std::chrono::high_resolution_clock::now();

    return std::chrono::duration<double>(end - start).count() / measure_cnt;
}

void MainWindow::on_drawButton_clicked()
{
    scene->clear();

    bool ok1, ok2, ok3, ok4;
    int a = ui->aEdit->text().toInt(&ok1);
    int b = ui->bEdit->text().toInt(&ok2);
    int points = ui->pointsEdit->text().toInt(&ok3);
    int measure_cnt = ui->countEdit->text().toInt(&ok4);

    if (!(ok1 && ok2) || a <= 0 || a <= 0)
    {
        logError("Некорректные параметры эллипса!");
        return;
    }
    else if (!ok4 || measure_cnt <= 0)
    {
        logError("Некорректное количество замеров!");
        return;
    }
    else if (!ui->canonicalCheck->isChecked() && !ui->paramCheck->isChecked())
    {
        logError("Выберите алгоритмы отрисовки!");
        return;
    }

    int width = ui->graphicsView->width();
    int height = ui->graphicsView->height();

    QImage image(width,height,QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);

    QPoint center(width / 2,height / 2);

    ui->resultTable->setRowCount(0);

    if (ui->canonicalCheck->isChecked())
    {
        painter.setPen(canonicalColor);
        DrawEllipseCanonical(painter, center, a, b);

        double time = measureCanonical(painter, center, a, b, measure_cnt);

        int row = ui->resultTable->rowCount();
        ui->resultTable->insertRow(row);

        ui->resultTable->setItem(row,0,new QTableWidgetItem("CANONICAL"));
        ui->resultTable->setItem(row,1,new QTableWidgetItem(QString::number(time, 'f', 6)));
    }

    if (ui->paramCheck->isChecked())
    {
        if (!ok3 || points <= 0)
        {
            logError("Некорректное количество точек для отрисовки!");
            return;
        }

        painter.setPen(paramColor);
        DrawEllipseParametric(painter, center, a, b, points);

        double time = measureParam(painter, center, a, b, points, measure_cnt);

        int row = ui->resultTable->rowCount();
        ui->resultTable->insertRow(row);

        ui->resultTable->setItem(row,0,new QTableWidgetItem("PARAM"));
        ui->resultTable->setItem(row,1,new QTableWidgetItem(QString::number(time, 'f', 6)));
    }

    scene->addPixmap(QPixmap::fromImage(image));
}

void MainWindow::on_watermelonButton_clicked()
{
    scene->clear();

    bool ok1, ok2, ok3, ok4;
    int a = ui->aEdit->text().toInt(&ok1);
    int b = ui->bEdit->text().toInt(&ok2);
    int points = ui->pointsEdit->text().toInt(&ok3);
    int N = ui->ellipseCountEdit->text().toInt(&ok4);

    if (!(ok1 && ok2) || a <= 0 || b <= 0)
    {
        logError("Некорректные параметры эллипса!");
        return;
    }

    if (!ok4 || N <= 1)
    {
        logError("Некорректное количество эллипсов!");
        return;
    }

    if (!ui->canonicalCheck->isChecked() && !ui->paramCheck->isChecked())
    {
        logError("Выберите алгоритм!");
        return;
    }

    int width = ui->graphicsView->width();
    int height = ui->graphicsView->height();

    QImage image(width, height, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    QPoint center(width /2, height / 2);

    int A = std::max(a, b);
    int B = std::min(a, b);
    bool horizontal = (a >= b);

    double c = std::sqrt(A*A - B*B);

    for (int i = N; i >= 0; i--)
    {
        double Bi = (double)B * i / N;
        double Ai = std::sqrt(Bi*Bi + c*c);

        int ai_i = std::round(Ai);
        int bi_i = std::round(Bi);

        int drawA = horizontal ? ai_i : bi_i;
        int drawB = horizontal ? bi_i : ai_i;

        if (ui->canonicalCheck->isChecked())
        {
            painter.setPen(canonicalColor);
            DrawEllipseCanonical(painter, center, drawA, drawB);
        }

        if (ui->paramCheck->isChecked())
        {
            if (!ok3 || points <= 0)
            {
                logError("Некорректное количество точек!");
                return;
            }

            painter.setPen(paramColor);
            DrawEllipseParametric(painter, center, drawA, drawB, points);
        }
    }

    scene->addPixmap(QPixmap::fromImage(image));
}

void MainWindow::logError(QString text)
{
    ui->logBox->append(text);
}

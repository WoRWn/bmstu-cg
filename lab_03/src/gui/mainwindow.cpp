#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QColorDialog>
#include <QTableWidgetItem>
#include "geometry.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);

    connect(ui->libColorBtn,&QPushButton::clicked,this,&MainWindow::chooseLibColor);
    connect(ui->ddaColorBtn,&QPushButton::clicked,this,&MainWindow::chooseDDAColor);
    connect(ui->brsFloatColorBtn,&QPushButton::clicked,this,&MainWindow::chooseBresFloatColor);
    connect(ui->brsIntColorBtn,&QPushButton::clicked,this,&MainWindow::chooseBresIntColor);
    connect(ui->brsAAColorBtn,&QPushButton::clicked,this,&MainWindow::chooseBresAAColor);
    connect(ui->wuColorBtn,&QPushButton::clicked,this,&MainWindow::chooseWuColor);

    ui->resultTable->setRowCount(0);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::logError(QString text)
{
    ui->logBox->append(text);
}

void MainWindow::addResult(QString algo, int steps, int pixels, double time)
{
    int row = ui->resultTable->rowCount();
    ui->resultTable->insertRow(row);

    ui->resultTable->setItem(row,0,new QTableWidgetItem(algo));
    ui->resultTable->setItem(row,1,new QTableWidgetItem(QString::number(steps)));
    ui->resultTable->setItem(row,2,new QTableWidgetItem(QString::number(pixels)));
    ui->resultTable->setItem(row,3,new QTableWidgetItem(QString::number(time, 'f', 6)));
}

void MainWindow::on_drawButton_clicked()
{
    bool ok1,ok2,ok3,ok4,ok5;
    int x1 = ui->x1Edit->text().toInt(&ok1);
    int y1 = ui->y1Edit->text().toInt(&ok2);
    int x2 = ui->x2Edit->text().toInt(&ok3);
    int y2 = ui->y2Edit->text().toInt(&ok4);
    int measure_cnt = ui->countEdit->text().toInt(&ok5);

    if (!(ok1 && ok2 && ok3 && ok4))
    {
        logError("Некорректные координаты!");
        return;
    }
    else if (!ok5)
    {
        logError("Некорректное количество замеров!");
        return;
    }

    ui->resultTable->setRowCount(0);

    int w = ui->graphicsView->width();
    int h = ui->graphicsView->height();

    QImage image(w, h, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);

    QPoint p1(x1,y1);
    QPoint p2(x2,y2);

    DrawLineData data;

    if (!isAnyChecked())
    {
        logError("Выберите алгоритмы отрисовки!");
        return;
    }

    if (ui->libCheck->isChecked())
    {
        painter.setPen(libColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineStandart(painter, p1, p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("LIB",data.steps_cnt,data.pixel_cnt, avg);
    }

    if (ui->ddaCheck->isChecked())
    {
        painter.setPen(ddaColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineDigitalDifferentialAnalyzer(painter, p1, p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("DDA",data.steps_cnt,data.pixel_cnt,avg);
    }

    if (ui->brsFloatCheck->isChecked())
    {
        painter.setPen(brsFloatColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineBresenhamFloat(painter,p1,p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("BRS_FLOAT",data.steps_cnt,data.pixel_cnt,avg);
    }

    if (ui->brsIntCheck->isChecked())
    {
        painter.setPen(brsIntColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineBresenhamInt(painter,p1,p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("BRS_INT",data.steps_cnt,data.pixel_cnt,avg);
    }

    if (ui->brsAACheck->isChecked())
    {
        painter.setPen(brsAAColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineBresenhamAntialiasing(painter,p1,p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("BRS_AA",data.steps_cnt,data.pixel_cnt,avg);
    }

    if (ui->wuCheck->isChecked())
    {
        painter.setPen(wuColor);

        auto start = std::chrono::high_resolution_clock::now();

        for (size_t i = 0; i < measure_cnt; i++)
            data = DrawLineWu(painter,p1,p2);

        auto end = std::chrono::high_resolution_clock::now();

        double total = std::chrono::duration<double>(end-start).count();
        double avg = total / measure_cnt;
        addResult("WU",data.steps_cnt,data.pixel_cnt,avg);
    }

    painter.end();

    QPixmap pixmap = QPixmap::fromImage(image);

    scene->clear();
    scene->addPixmap(pixmap);
}

void MainWindow::on_drawDiskButton_clicked()
{
    bool ok;
    int points_cnt = ui->diskPointsEdit->text().toInt(&ok);

    if (!ok)
    {
        logError("Некорректное количество точек!");
        return;
    }

    int w = ui->graphicsView->width();
    int h = ui->graphicsView->height();
    QImage image(w, h, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);

    DrawMode mode;
    if (ui->libCheck->isChecked())
    {
        painter.setPen(libColor);
        mode = LIB;
    }
    else if (ui->ddaCheck->isChecked())
    {
        painter.setPen(ddaColor);
        mode = DDA;
    }
    else if (ui->brsIntCheck->isChecked())
    {
        painter.setPen(brsIntColor);
        mode = BRS_INT; 
    }
    else if (ui->brsFloatCheck->isChecked())
    {
        painter.setPen(brsFloatColor);
        mode = BRS_FLOAT;
    }
    else if (ui->brsAACheck->isChecked())
    {
        painter.setPen(brsAAColor);
        mode = BRS_AA;
    }
    else if (ui->wuCheck->isChecked())
    {
        painter.setPen(wuColor);
        mode = WU;
    }
    else
    {
        logError("Выберите алгоритм отрисовки!");
        return;
    }

    DrawDisk(painter, points_cnt, mode);

    painter.end();

    QPixmap pixmap = QPixmap::fromImage(image);

    scene->clear();
    scene->addPixmap(pixmap);
}

void MainWindow::chooseLibColor()
{
    libColor = QColorDialog::getColor();
}

void MainWindow::chooseDDAColor()
{
    ddaColor = QColorDialog::getColor();
}

void MainWindow::chooseBresFloatColor()
{
    brsFloatColor = QColorDialog::getColor();
}

void MainWindow::chooseBresIntColor()
{
    brsIntColor = QColorDialog::getColor();
}

void MainWindow::chooseBresAAColor()
{
    brsAAColor = QColorDialog::getColor();
}

void MainWindow::chooseWuColor()
{
    wuColor = QColorDialog::getColor();
}

bool MainWindow::isAnyChecked()
{
    return ui->libCheck->isChecked() || ui->ddaCheck->isChecked() || ui->brsFloatCheck->isChecked() ||
            ui->brsIntCheck->isChecked() || ui->brsAACheck->isChecked() || ui->wuCheck->isChecked();
}   

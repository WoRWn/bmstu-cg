#pragma once

#include <QMainWindow>
#include <QGraphicsScene>
#include <QColor>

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

    void on_canonicalColorBtn_clicked();
    void on_paramColorBtn_clicked();
    void on_drawButton_clicked();
    void on_watermelonButton_clicked();

    void logError(QString text);

private:

    Ui::MainWindow *ui;

    QGraphicsScene *scene;

    QColor canonicalColor = Qt::red;
    QColor paramColor = Qt::blue;

    double measureCanonical(QPainter &painter, const QPoint &center, int a, int b, int measure_cnt);
    double measureParam(QPainter &painter, const QPoint &center, int a, int b, int points, int measure_cnt);
};
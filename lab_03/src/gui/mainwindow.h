#ifndef MAINWINDOW_H
#define MAINWINDOW_H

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

    void on_drawButton_clicked();
    void on_drawDiskButton_clicked();

    void chooseLibColor();
    void chooseDDAColor();
    void chooseBresFloatColor();
    void chooseBresIntColor();
    void chooseBresAAColor();
    void chooseWuColor();

    bool isAnyChecked();

private:

    Ui::MainWindow *ui;

    QGraphicsScene *scene;

    QColor libColor = Qt::black;
    QColor ddaColor = Qt::red;
    QColor brsFloatColor = Qt::green;
    QColor brsIntColor = Qt::blue;
    QColor brsAAColor = Qt::magenta;
    QColor wuColor = Qt::cyan;

    void logError(QString text);
    void addResult(QString algo, int steps, int pixels, double time);
};

#endif

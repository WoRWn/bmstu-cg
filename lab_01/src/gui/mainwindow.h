#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "geometry.h"
#include "ui_mainwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

typedef enum
{
    OK,
    EMPTY_ENTRY_FIELD,
    INVALID_X,
    INVALID_Y,
    DUPLICATE_POINT,
    POINT_NOT_SELECTED,
    EMPTY_TABLE,
    NOT_ENOUGH_POINTS,
    INVALID_CIRCLE_POINTS
} exit_t;

class MainWindow : public QMainWindow
{
    Q_OBJECT

  public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  private slots:
    void on_AddPointButton_clicked();

    void on_DeletePointButton_clicked();

    void on_DeleteAllPointsButton_clicked();

    void on_ChangePointButton_clicked();

    void on_ResultButton_clicked();

    void on_InfoAction_triggered();

    exit_t ParsePointFields(QPointF &point);

    void ClearPointFields(void);

    void PrintErrors(exit_t exit_code);

  private:
    Ui::MainWindow *ui;
    std::vector<QPointF> points;
    QGraphicsScene *scene;
};
#endif // MAINWINDOW_H

#include "table_op.h"
#include <cstdio>

void TableAppendPoint(QTableWidget *table, QPointF point)
{
    int row = table->rowCount();

    table->insertRow(row);
    table->setItem(row, 0, new QTableWidgetItem(QString::number(point.x())));
    table->setItem(row, 1, new QTableWidgetItem(QString::number(point.y())));
}

QPointF TableGetPoint(QTableWidget *table, int cur_row)
{
    QTableWidgetItem *item_x = table->item(cur_row, 0);
    QTableWidgetItem *item_y = table->item(cur_row, 1);

    double value_x = item_x->text().toDouble();
    double value_y = item_y->text().toDouble();

    return { value_x, value_y };
}

void TableDeletePoint(QTableWidget *table, int cur_row)
{
    table->removeRow(cur_row);
}

void TableClear(QTableWidget *table, size_t rows)
{
    for (size_t i = 0; i < rows; i++)
        table->removeRow(0);
}

void TableChangePoint(QTableWidget *table, QPointF new_point, int cur_row)
{
    QTableWidgetItem *item_x = table->item(cur_row, 0);
    QTableWidgetItem *item_y = table->item(cur_row, 1);

    item_x->setText(QString::number(new_point.x()));
    item_y->setText(QString::number(new_point.y()));
}

#ifndef TABLE_OP_H
#define TABLE_OP_H

#include <QTableWidgetItem>
#include "geometry.h"

void TableAppendPoint(QTableWidget *table, QPointF point);
QPointF TableGetPoint(QTableWidget *table, int cur_row);
void TableDeletePoint(QTableWidget *table, int cur_row);
void TableClear(QTableWidget *table, size_t rows);
void TableChangePoint(QTableWidget *table, QPointF new_point, int cur_row);

#endif // TABLE_OP_H

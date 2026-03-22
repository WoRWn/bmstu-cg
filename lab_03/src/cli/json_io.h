#ifndef JSON_IO_H
#define JSON_IO_H

#include <QPoint>
#include <QColor>

#include "geometry.h"
#include "nlohmann/json.hpp"

using duration_time_t = std::chrono::duration<double>;

typedef struct 
{
    std::string algo;
    int width;
    int height;

    QPoint p1;
    QPoint p2;

    QColor color;

    int count;
    std::string outfile;
} InputData;

typedef enum
{
    OK,
    INVALID_FILE_DATA
} ExitCode;

ExitCode input_json(nlohmann::json data_json, InputData &data);
void output_json(const DrawLineData &data, duration_time_t time);

#endif
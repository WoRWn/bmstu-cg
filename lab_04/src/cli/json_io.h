#pragma once
#include <QColor>
#include <QPoint>
#include <nlohmann/json.hpp>

struct InputData {
    std::string algo;
    int width;
    int height;
    QPoint center;
    int a, b;
    QColor color;
    int points;
    int count; 
    std::string outfile;
};

using duration_time_t = std::chrono::duration<double>;

enum ExitCode {
    OK,
    INVALID_FILE_DATA
};

ExitCode input_json(const nlohmann::json& data_json, InputData &data);
void output_json(duration_time_t time);
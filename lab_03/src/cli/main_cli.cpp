#include <iostream>
#include <fstream>
#include <chrono>

#include <QImage>
#include <QPainter>

#include "json_io.h"
#include "geometry.h"

static DrawLineData MeasureDrawAlgoritm(duration_time_t &time, int measure_cnt, QPainter &painter, const QPoint &p1, const QPoint &p2, DrawLineData (*DrawFunc)(QPainter &, const QPoint &, const QPoint &));

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cout << "Некорркетные аргументы!\n";
        return 1;
    }

    std::ifstream file(argv[1]);

    if (!file.is_open())
    {
        std::cout << "Некорректный файл!\n";
        return 1;
    }

    nlohmann::json data_json;
    file >> data_json;

    InputData data;

    if (input_json(data_json, data) != OK || data.count <= 0)
    {
        std::cout << "Некорректные данные в файле!\n";
        return 1;
    }

    QImage image(data.width, data.height, QImage::Format_ARGB32);
    image.fill(Qt::white);

    QPainter painter(&image);
    painter.setPen(data.color);

    DrawLineData res;
    duration_time_t time;

    std::unordered_map<std::string, DrawLineData (*)(QPainter &, const QPoint &, const QPoint &)> algos =
    {
        {"LIB", DrawLineStandart},
        {"DDA", DrawLineDigitalDifferentialAnalyzer},
        {"BRS_F", DrawLineBresenhamFloat},
        {"BRS_INT", DrawLineBresenhamInt},
        {"BRS_AA", DrawLineBresenhamAntialiasing},
        {"WU", DrawLineWu}
    };
    
    res = MeasureDrawAlgoritm(time, data.count, painter, data.p1, data.p2, algos[data.algo]);

    output_json(res, time);

    if (data.outfile != "none")
        image.save(QString::fromStdString(data.outfile));

    return 0;
}

static DrawLineData MeasureDrawAlgoritm(duration_time_t &time, int measure_cnt, QPainter &painter, const QPoint &p1, const QPoint &p2, DrawLineData (*DrawFunc)(QPainter &, const QPoint &, const QPoint &))
{
    auto start = std::chrono::high_resolution_clock::now();

    DrawLineData data;

    for (size_t i = 0; i < measure_cnt; i++)
        data = DrawFunc(painter, p1, p2);

    auto end = std::chrono::high_resolution_clock::now();

    duration_time_t total = std::chrono::duration_cast<duration_time_t>(end - start);
    time = total / measure_cnt;
    return data;
}
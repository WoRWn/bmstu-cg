#include <fstream>
#include <chrono>
#include <QImage>
#include <QPainter>
#include "json_io.h"
#include "geometry.h"
#include <QDir>

int main(int argc, char *argv[])
{
    if (argc < 2) 
        return 1;

    std::ifstream file(argv[1]);
    if (!file.is_open()) 
        return 1;

    nlohmann::json data_json;
    file >> data_json;

    InputData data;
    if (input_json(data_json, data) != OK || data.count <= 0) 
        return 1;

    QImage image(data.width, data.height, QImage::Format_ARGB32);
    image.fill(Qt::white);
    QPainter painter(&image);
    painter.setPen(data.color);

    duration_time_t avg_time;

    if (data.algo == "GENERAL")
    {
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < data.count; i++) 
            DrawEllipseCanonical(painter, data.center, data.a, data.b);

        auto end = std::chrono::high_resolution_clock::now();

        avg_time = std::chrono::duration_cast<duration_time_t>(end - start) / data.count;
    }
    else if (data.algo == "PARAM")
    {
        auto start = std::chrono::high_resolution_clock::now();

        for (int i = 0; i < data.count; i++) 
            DrawEllipseParametric(painter, data.center, data.a, data.b, data.points);
        
        auto end = std::chrono::high_resolution_clock::now();

        avg_time = std::chrono::duration_cast<duration_time_t>(end - start) / data.count;
    }

    output_json(avg_time);

    if (data.outfile != "none")
    {
        QDir dir;
        dir.mkpath("out");  
        image.save("out/" + QString::fromStdString(data.outfile));
    }
    return 0;
}

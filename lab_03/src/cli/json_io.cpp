#include "json_io.h"
#include <iostream>

ExitCode input_json(nlohmann::json data_json, InputData &data)
{
    ExitCode exit_code = OK;

    try
    {
        data.algo = data_json["algo"];

        data.width  = data_json["canvas"][0];
        data.height = data_json["canvas"][1];

        int x1 = data_json["line"][0][0];
        int y1 = data_json["line"][0][1];
        int x2 = data_json["line"][1][0];
        int y2 = data_json["line"][1][1];

        data.p1 = QPoint(x1, y1);
        data.p2 = QPoint(x2, y2);

        int r = data_json["color"][0];
        int g = data_json["color"][1];
        int b = data_json["color"][2];

        data.color = QColor(r, g, b);

        data.count = data_json["count"];
        data.outfile = data_json["outfile"];
    }
    catch (...)
    {
        exit_code = INVALID_FILE_DATA;
    }

    return exit_code;
}

void output_json(const DrawLineData &data, duration_time_t time)
{
    std::cout << "{\n";
    std::cout << "    \"pixels\": " << data.pixel_cnt << ",\n";
    std::cout << "    \"steps\": " << data.steps_cnt << ",\n";
    std::cout << "    \"eltime\": " << time.count() << "\n";
    std::cout << "}\n";
}
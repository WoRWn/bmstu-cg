#include "json_io.h"
#include <iostream>

ExitCode input_json(const nlohmann::json& data_json, InputData &data)
{
    ExitCode exit_code = OK;
    try 
    {
        data.algo = data_json["algo"];
        data.points = data_json["points"];
        data.width = data_json["canvas"][0];
        data.height = data_json["canvas"][1];
        data.center = QPoint(data_json["center"][0], data_json["center"][1]);
        data.a = data_json["ab"][0];
        data.b = data_json["ab"][1];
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

void output_json(duration_time_t time)
{
    std::cout << "{\n";
    std::cout << "    \"elTime\": " << time.count() << "\n";
    std::cout << "}\n";
}
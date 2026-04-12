#include "json_io.h"

exit_t input_points_json(json points_json, points_vect_t &points_data, ind_map_t &points_indexes)
{
    exit_t exit_code = OK;
    for (size_t i = 0; i < points_json.size(); i++)
    {
        auto x = points_json[i]["x"];
        auto y = points_json[i]["y"];
        QPointF point(x, y);
        points_data.push_back(point);
        points_indexes[{x, y}] = i;
    }
    if (points_data.empty())
        exit_code = INVALID_FILE_DATA;
    return exit_code;
}

void output_points_json(const points_vect_t &res_points_data, ind_map_t &points_indexes, duration_time_t time)
{
    ind_vect_t indexes;
    for (const auto &point : res_points_data)
        indexes.push_back(points_indexes[{point.x(), point.y()}]);

    size_t size = indexes.size();
    std::cout << "{\n    \"result\": [";
    for (size_t i = 0; i < size; i++)
    {
        std::cout << indexes[i];
        if (i != size - 1)
            std::cout << ", ";
    }
    std::cout << "],\n";
    std::cout << "    \"eltime\": " << time.count() << "\n}\n";
}

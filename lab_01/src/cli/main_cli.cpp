
#include <fstream>
#include "geometry.h"
#include <chrono>
#include "json_io.h"
#include "errors.h"

static exit_t parse_args(std::string &filename, int argc, char *argv[]);
static duration_time_t measure_calc_max_area(points_vect_t &res_points, const points_vect_t &points);

int main(int argc, char *argv[])
{
    exit_t exit_code = OK;
    std::string filename;
    std::ifstream file;
        json points_json;
    if (parse_args(filename, argc, argv) == OK)
    {
        file.open(filename);
        if (!file.is_open())
            exit_code = INVALID_FILE;
        else
            file >> points_json;
    }

    if (exit_code == OK)
    {
        points_vect_t points;
        ind_map_t points_indexes;
        exit_code = input_points_json(points_json, points, points_indexes);

        if (exit_code == OK)
        {
            points_vect_t res_points;
            duration_time_t time = measure_calc_max_area(res_points, points);
            if (res_points.empty())
                exit_code = INVALID_CIRCLE_POINTS;
            else
                output_points_json(res_points, points_indexes, time);
        }
    }

    if (file.is_open())
        file.close();
    return exit_code;
}



static exit_t parse_args(std::string &filename, int argc, char *argv[])
{
    exit_t exit_code = OK;
    if (argc != 2)
        exit_code = INVALID_ARGS;
    else
        filename = argv[1];
    return exit_code;
}

static duration_time_t measure_calc_max_area(points_vect_t &res_points, const points_vect_t &points)
{
    auto start = std::chrono::high_resolution_clock::now();
    res_points = max_circle_intersection_area(points);
    auto end = std::chrono::high_resolution_clock::now();
    duration_time_t time = end - start;
    return time;
}

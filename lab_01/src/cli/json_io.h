#ifndef JSON_IO_H
#define JSON_IO_H

#include "nlohmann/json.hpp"
#include <vector>
#include <map>
#include "errors.h"
#include <iostream>
#include <QPointF>

using json = nlohmann::json;

using points_vect_t = std::vector<QPointF>;
using ind_map_t = std::map<std::pair<double, double>, size_t>;
using ind_vect_t = std::vector<size_t>;
using duration_time_t = std::chrono::duration<double>;

exit_t input_points_json(json points_json, points_vect_t &points_data, ind_map_t &points_indexes);
void output_points_json(const points_vect_t &res_points_data, ind_map_t &points_indexes, duration_time_t time);

#endif

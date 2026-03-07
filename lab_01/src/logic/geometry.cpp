#include "geometry.h"
#include <cmath>

#define EPS 1e-6
#define POINTS_CNT 4

static QPointF calc_line_center(QPointF point_a, QPointF point_b);
static line_coeff_t calc_line_coeff(QPointF point_a, QPointF point_b);
static QPointF calc_lines_intersection(line_coeff_t line_1,
                                       line_coeff_t line_2);
static double calc_circle_segment_area(double radius, double chord);
static vector_t calc_line_normal(line_coeff_t line);
static double calc_segment_area(QPointF a, QPointF b, QPointF c);
static int points_on_line(QPointF point_a, QPointF point_b, QPointF point_c);
static vector<QPointF> update_result_points(QPointF point_a, QPointF point_b,
                                            QPointF point_c, QPointF point_d);

vector<QPointF> max_circle_intersection_area(const vector<QPointF> &points) {
  size_t n = points.size();
  if (n < 4)
    return {};

  double max_total_area_area = 0.0;
  int best_indices[4] = {-1, -1, -1, -1};
  for (size_t i = 0; i < n; i++) {
    for (size_t j = i + 1; j < n; j++) {
      double first_max_area = -1.0, second_max_area = -1.0;
      int first_max_k = -1, second_max_k = -1;
      for (size_t k = 0; k < n; k++) {
        if (!(k == i || k == j ||
              points_on_line(points[i], points[j], points[k]))) {
          double current_area =
              calc_segment_area(points[i], points[j], points[k]);
          if (current_area > first_max_area) {
            second_max_area = first_max_area;
            second_max_k = first_max_k;
            first_max_area = current_area;
            first_max_k = k;
          } else if (current_area > second_max_area) {
            second_max_area = current_area;
            second_max_k = k;
          }
        }
      }

      if (first_max_k != -1 && second_max_k != -1) {
        double total_area = first_max_area + second_max_area;
        if (total_area > max_total_area_area) {
          max_total_area_area = total_area;
          best_indices[0] = i;
          best_indices[1] = j;
          best_indices[2] = first_max_k;
          best_indices[3] = second_max_k;
        }
      }
    }
  }

  vector<QPointF> res = {};
  if (best_indices[0] != -1)
    res = {points[best_indices[0]], points[best_indices[1]],
           points[best_indices[2]], points[best_indices[3]]};
  return res;
}

QPointF calc_circle_center(QPointF point_a, QPointF point_b, QPointF point_c) {
  QPointF center_ab = calc_line_center(point_a, point_b);
  QPointF center_ac = calc_line_center(point_a, point_c);

  vector_t normal_ab = calc_line_normal(calc_line_coeff(point_a, point_b));
  vector_t normal_ac = calc_line_normal(calc_line_coeff(point_a, point_c));

  line_coeff_t normal_line_ab = calc_line_coeff(
      center_ab, {center_ab.x() + normal_ab.dx, center_ab.y() + normal_ab.dy});
  line_coeff_t normal_line_ac = calc_line_coeff(
      center_ac, {center_ac.x() + normal_ac.dx, center_ac.y() + normal_ac.dy});

  return calc_lines_intersection(normal_line_ab, normal_line_ac);
}

double calc_line_len(QPointF point_a, QPointF point_b) {
  return sqrt(pow(point_b.x() - point_a.x(), 2) +
              pow(point_b.y() - point_a.y(), 2));
}

QPointF point_init(void) { return {0, 0}; }

int is_point_unique(vector<QPointF> points, QPointF point) {
  int is_unique = 1;
  for (size_t i = 0; i < points.size() && is_unique; i++)
    if (point.x() == points[i].x() && point.y() == points[i].y())
      is_unique = 0;
  return is_unique;
}

static double calc_segment_area(QPointF a, QPointF b, QPointF c) {
  QPointF center = calc_circle_center(a, b, c);
  double radius = calc_line_len(center, a);
  double chord = calc_line_len(a, b);
  return calc_circle_segment_area(radius, chord);
}

static QPointF calc_line_center(QPointF point_a, QPointF point_b) {
  return {(point_a.x() + point_b.x()) / 2, (point_a.y() + point_b.y()) / 2};
}

static line_coeff_t calc_line_coeff(QPointF point_a, QPointF point_b) {
  double A = point_a.y() - point_b.y();
  double B = point_b.x() - point_a.x();
  double C = point_a.x() * point_b.y() - point_b.x() * point_a.y();
  return {A, B, C};
}

static QPointF calc_lines_intersection(line_coeff_t line_1,
                                       line_coeff_t line_2) {
  double det = line_1.A * line_2.B - line_2.A * line_1.B;
  double x = 0, y = 0;
  if (fabs(det) >= EPS) {
    x = (line_1.B * line_2.C - line_2.B * line_1.C) / det;
    y = (line_1.C * line_2.A - line_2.C * line_1.A) / det;
  }
  return {x, y};
}

static double calc_circle_segment_area(double radius, double chord) {
  double angle = 2 * asin(chord / (radius * 2));
  return pow(radius, 2) / 2 * (angle - sin(angle));
}

static int points_on_line(QPointF point_a, QPointF point_b, QPointF point_c) {
  double triangle_area =
      fabs((point_b.x() - point_a.x()) * (point_c.y() - point_a.y()) -
           (point_c.x() - point_a.x()) * (point_b.y() - point_a.y())) /
      2;
  return triangle_area < EPS;
}

static vector_t calc_line_normal(line_coeff_t line) { return {line.A, line.B}; }

static vector<QPointF> update_result_points(QPointF point_a, QPointF point_b,
                                            QPointF point_c, QPointF point_d) {
  vector<QPointF> res_points;
  res_points.push_back(point_a);
  res_points.push_back(point_b);
  res_points.push_back(point_c);
  res_points.push_back(point_d);
  return res_points;
}

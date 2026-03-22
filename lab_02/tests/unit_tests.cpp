#include "geometry.h"
#include <QLineF>
#include <QPointF>
#include <QtMath>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#define EPS 1e-6

using namespace std;

struct TestCase
{
    QPointF start;
    QPointF expected;
    QPointF param_p;
    double param_val;
    QLineF param_l;
};

static bool is_equal(const QPointF &p1, const QPointF &p2)
{
    return abs(p1.x() - p2.x()) < EPS && abs(p1.y() - p2.y()) < EPS;
}

int main(void)
{
    vector<pair<string, TestCase>> shift_tests = {{"shift_1", {QPointF(0, 0), QPointF(10, 10), QPointF(10, 10), 0, QLineF()}}, {"shift_2", {QPointF(1, -1), QPointF(0, 0), QPointF(-1, 1), 0, QLineF()}}};

    vector<pair<string, TestCase>> rotate_tests = {{"rotate_1", {QPointF(1, 0), QPointF(0, 1), QPointF(0, 0), 90.0, QLineF()}}, {"rotate_2", {QPointF(5, 5), QPointF(5, 5), QPointF(5, 5), 45.0, QLineF()}}};

    vector<pair<string, TestCase>> scale_tests = {{"scale_1", {QPointF(2, 2), QPointF(4, 4), QPointF(0, 0), 2.0, QLineF()}}, {"scale_2", {QPointF(10, 10), QPointF(5, 5), QPointF(0, 0), 0.5, QLineF()}}};

    vector<pair<string, TestCase>> reflect_p_tests = {{"reflect_p_1", {QPointF(1, 1), QPointF(-1, -1), QPointF(0, 0), 0, QLineF()}}, {"reflect_p_2", {QPointF(5, 5), QPointF(1, 1), QPointF(3, 3), 0, QLineF()}}};

    vector<pair<string, TestCase>> reflect_l_tests = {{"reflect_l_1", {QPointF(1, 0), QPointF(-1, 0), QPointF(0, 0), 0, QLineF(QPointF(0, -1), QPointF(0, 1))}}, {"reflect_l_2", {QPointF(0, 1), QPointF(0, -1), QPointF(0, 0), 0, QLineF(QPointF(1, 0), QPointF(-1, 0))}}};

    int total_tests = shift_tests.size() + rotate_tests.size() + scale_tests.size() + reflect_p_tests.size() + reflect_l_tests.size();
    int passed = 0;

    for (auto &[name, tc] : shift_tests)
    {
        PointShift(tc.start, tc.param_p);
        if (is_equal(tc.start, tc.expected))
        {
            cout << name << " PASSED" << endl;
            passed++;
        }
        else
            cout << name << " FAILED" << endl;
    }

    for (auto &[name, tc] : rotate_tests)
    {
        PointRotate(tc.start, tc.param_p, tc.param_val);
        if (is_equal(tc.start, tc.expected))
        {
            cout << name << " PASSED" << endl;
            passed++;
        }
        else
            cout << name << " FAILED" << endl;
    }

    for (auto &[name, tc] : scale_tests)
    {
        PointScale(tc.start, tc.param_p, tc.param_val);
        if (is_equal(tc.start, tc.expected))
        {
            cout << name << " PASSED" << endl;
            passed++;
        }
        else
            cout << name << " FAILED" << endl;
    }

    for (auto &[name, tc] : reflect_p_tests)
    {
        PointReflectByPoint(tc.start, tc.param_p);
        if (is_equal(tc.start, tc.expected))
        {
            cout << name << " PASSED" << endl;
            passed++;
        }
        else
            cout << name << " FAILED" << endl;
    }

    for (auto &[name, tc] : reflect_l_tests)
    {
        PointReflectByLine(tc.start, tc.param_l);
        if (is_equal(tc.start, tc.expected))
        {
            cout << name << " PASSED" << endl;
            passed++;
        }
        else
            cout << name << " FAILED" << endl;
    }

    cout << "PASSED_COUNT: " << passed << endl;
    cout << "FAILED_COUNT: " << total_tests - passed << endl;

    return (passed == total_tests) ? 0 : 1;
}
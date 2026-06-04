#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include "geometry.h"

struct TestResult
{
    std::string name;
    std::string status;
    std::string details;
};

static std::vector<TestResult> results;

void assert_true(bool condition, const std::string &msg)
{
    if (!condition)
        throw std::runtime_error(msg);
}

void assert_near(double expected, double actual, double eps, const std::string &msg)
{
    if (std::abs(expected - actual) > eps)
    {
        throw std::runtime_error(msg + " (expected: " + std::to_string(expected) +
                                ", got: " + std::to_string(actual) + ")");
    }
}

void save_results_json(const std::vector<TestResult> &results, const std::string &filename)
{
    std::ofstream f(filename);
    f << "[\n";
    for (size_t i = 0; i < results.size(); ++i)
    {
        const auto &r = results[i];
        f << "  {\n";
        f << "    \"name\": \"" << r.name << "\",\n";
        f << "    \"status\": \"" << r.status << "\",\n";
        f << "    \"details\": \"" << r.details << "\"\n";
        f << "  }" << (i + 1 < results.size() ? "," : "") << "\n";
    }
    f << "]\n";
}

void test_segment_fully_inside_square()
{
    std::vector<QPoint> square = {{100, 100}, {300, 100}, {300, 300}, {100, 300}};
    EdgeList edges = createPolygonEdges(square);

    Point2D p1(150, 150);
    Point2D p2(250, 250);

    try
    {
        bool result = clipSegmentCyrusBeck(p1, p2, edges);
        assert_true(result, "Должен вернуться true");
        assert_near(150, p1.x, 1e-6, "p1.x");
        assert_near(150, p1.y, 1e-6, "p1.y");
        assert_near(250, p2.x, 1e-6, "p2.x");
        assert_near(250, p2.y, 1e-6, "p2.y");
        results.push_back({"TEST_SEGMENT_FULLY_INSIDE_SQUARE", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_SEGMENT_FULLY_INSIDE_SQUARE", "FAILED", e.what()});
    }
}

void test_diagonal_segment_clipping_square()
{
    std::vector<QPoint> square = {{100, 100}, {300, 100}, {300, 300}, {100, 300}};
    EdgeList edges = createPolygonEdges(square);

    Point2D p1(50, 50);
    Point2D p2(350, 350);

    try
    {
        bool result = clipSegmentCyrusBeck(p1, p2, edges);
        assert_true(result, "Должен вернуться true");
        assert_near(100, p1.x, 1e-6, "p1.x должен быть 100");
        assert_near(100, p1.y, 1e-6, "p1.y должен быть 100");
        results.push_back({"TEST_DIAGONAL_SEGMENT_CLIPPING_SQUARE", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_DIAGONAL_SEGMENT_CLIPPING_SQUARE", "FAILED", e.what()});
    }
}

int main()
{
    test_segment_fully_inside_square();
    test_diagonal_segment_clipping_square();

    int passed = 0;
    for (const auto &r : results)
    {
        if (r.status == "PASSED")
            passed++;
        std::cout << r.name << ": " << r.status << "\n";
    }

    save_results_json(results, "out/unit_tests_details.json");

    std::cout << "PASSED_COUNT: " << passed << "\n";
    std::cout << "FAILED_COUNT: " << (int)results.size() - passed << "\n";

    return (passed == (int)results.size()) ? 0 : 1;
}

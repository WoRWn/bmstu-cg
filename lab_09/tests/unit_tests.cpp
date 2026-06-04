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
        throw std::runtime_error(msg + " (expected: " + std::to_string(expected) + ", got: " + std::to_string(actual) + ")");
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

void test_polygon_fully_inside()
{
    std::vector<QPoint> clipper = {{100, 100}, {300, 100}, {300, 300}, {100, 300}};
    EdgeList edges = createPolygonEdges(clipper);
    
    Polygon subject = {{150, 150}, {200, 150}, {200, 200}, {150, 200}};
    
    try
    {
        Polygon result = clipPolygonSutherlandHodgman(subject, edges);
        assert_true(result.size() == 4, "Должно остаться 4 вершины");
        results.push_back({"TEST_POLYGON_FULLY_INSIDE", "PASSED", ""});
    }
    catch (const std::exception &e)
        results.push_back({"TEST_POLYGON_FULLY_INSIDE", "FAILED", e.what()});
}

void test_polygon_partial_clip()
{
    std::vector<QPoint> clipper = {{100, 100}, {300, 100}, {300, 300}, {100, 300}};
    EdgeList edges = createPolygonEdges(clipper);
    
    Polygon subject = {{50, 50}, {200, 50}, {200, 200}, {50, 200}};
    
    try
    {
        Polygon result = clipPolygonSutherlandHodgman(subject, edges);
        assert_true(result.size() >= 3, "Должен остаться многоугольник");
        results.push_back({"TEST_POLYGON_PARTIAL_CLIP", "PASSED", ""});
    }
    catch (const std::exception &e)
        results.push_back({"TEST_POLYGON_PARTIAL_CLIP", "FAILED", e.what()});
}

void test_convex_check_square()
{
    std::vector<QPoint> square = {{100, 100}, {300, 100}, {300, 300}, {100, 300}};
    
    try
    {
        bool result = isConvex(square);
        assert_true(result, "Квадрат должен быть выпуклым");
        results.push_back({"TEST_CONVEX_CHECK_SQUARE", "PASSED", ""});
    }
    catch (const std::exception &e)
        results.push_back({"TEST_CONVEX_CHECK_SQUARE", "FAILED", e.what()});
}

void test_convex_check_concave()
{
    std::vector<QPoint> concave = {{100, 100}, {200, 150}, {300, 100}, {300, 300}, {100, 300}};
    
    try
    {
        bool result = isConvex(concave);
        assert_true(!result, "Вогнутый многоугольник не должен быть выпуклым");
        results.push_back({"TEST_CONVEX_CHECK_CONCAVE", "PASSED", ""});
    }
    catch (const std::exception &e)
        results.push_back({"TEST_CONVEX_CHECK_CONCAVE", "FAILED", e.what()});
}

int main()
{
    test_polygon_fully_inside();
    test_polygon_partial_clip();
    test_convex_check_square();
    test_convex_check_concave();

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
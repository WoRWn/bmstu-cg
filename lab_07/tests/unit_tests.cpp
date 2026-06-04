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

void assert_equal_int(int expected, int actual, const std::string &msg)
{
    if (expected != actual)
    {
        throw std::runtime_error(msg + " (expected: " + std::to_string(expected) +
                                ", got: " + std::to_string(actual) + ")");
    }
}

void assert_true(bool condition, const std::string &msg)
{
    if (!condition)
        throw std::runtime_error(msg);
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

void test_segment_fully_inside()
{
    int x1 = 150, y1 = 150, x2 = 250, y2 = 250;
    bool result = clipSegmentCohenSutherland(x1, y1, x2, y2, 100, 300, 100, 300);

    try
    {
        assert_true(result, "Должен вернуться true");
        assert_equal_int(150, x1, "x1");
        assert_equal_int(150, y1, "y1");
        assert_equal_int(250, x2, "x2");
        assert_equal_int(250, y2, "y2");
        results.push_back({"TEST_SEGMENT_FULLY_INSIDE", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_SEGMENT_FULLY_INSIDE", "FAILED", e.what()});
    }
}

void test_diagonal_segment_clipping()
{
    int x1 = 50, y1 = 50, x2 = 350, y2 = 350;
    bool result = clipSegmentCohenSutherland(x1, y1, x2, y2, 100, 300, 100, 300);

    try
    {
        assert_true(result, "Должен вернуться true");
        assert_equal_int(100, x1, "x1 должен быть 100");
        assert_equal_int(100, y1, "y1 должен быть 100");
        assert_equal_int(300, x2, "x2 должен быть 300");
        assert_equal_int(300, y2, "y2 должен быть 300");
        results.push_back({"TEST_DIAGONAL_SEGMENT_CLIPPING", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_DIAGONAL_SEGMENT_CLIPPING", "FAILED", e.what()});
    }
}

int main()
{
    test_segment_fully_inside();
    test_diagonal_segment_clipping();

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
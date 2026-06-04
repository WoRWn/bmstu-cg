#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cmath>
#include <QMatrix4x4>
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

void test_qmatrix4x4_rotation_z()
{
    try
    {
        QMatrix4x4 m;
        m.setToIdentity();
        m.rotate(90.0f, 0.0f, 0.0f, 1.0f);

        assert_near(m(0, 0), 0.0, 1e-6, "m(0,0) should be ~0");
        assert_near(m(0, 1), -1.0, 1e-6, "m(0,1) should be ~-1");
        assert_near(m(1, 0), 1.0, 1e-6, "m(1,0) should be ~1");
        assert_near(m(1, 1), 0.0, 1e-6, "m(1,1) should be ~0");
        assert_near(m(2, 2), 1.0, 1e-6, "m(2,2) should remain 1");

        results.push_back({"TEST_QMATRIX4X4_ROTATION_Z", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_QMATRIX4X4_ROTATION_Z", "FAILED", e.what()});
    }
}

void test_qmatrix4x4_scaling()
{
    try
    {
        QMatrix4x4 m;
        m.setToIdentity();
        m.scale(2.0f, 3.0f, 4.0f);

        assert_near(m(0, 0), 2.0, 1e-6, "m(0,0) should be 2");
        assert_near(m(1, 1), 3.0, 1e-6, "m(1,1) should be 3");
        assert_near(m(2, 2), 4.0, 1e-6, "m(2,2) should be 4");

        results.push_back({"TEST_QMATRIX4X4_SCALING", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_QMATRIX4X4_SCALING", "FAILED", e.what()});
    }
}

void test_floating_horizon_initialization()
{
    try
    {
        FloatingHorizon fh(200, 150);
        QImage img = fh.getImage();

        assert_true(img.width() == 200, "Width mismatch");
        assert_true(img.height() == 150, "Height mismatch");
        assert_true(img.format() == QImage::Format_RGB32, "Wrong image format");

        bool all_white = true;
        for (int y = 0; y < img.height() && all_white; ++y)
        {
            for (int x = 0; x < img.width(); ++x)
            {
                if (img.pixel(x, y) != qRgb(255, 255, 255))
                {
                    all_white = false;
                    break;
                }
            }
        }
        assert_true(all_white, "Image should be completely white after initialization");

        results.push_back({"TEST_FLOATING_HORIZON_INIT", "PASSED", ""});
    }
    catch (const std::exception &e)
    {
        results.push_back({"TEST_FLOATING_HORIZON_INIT", "FAILED", e.what()});
    }
}

int main()
{
    test_qmatrix4x4_rotation_z();
    test_qmatrix4x4_scaling();
    test_floating_horizon_initialization();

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
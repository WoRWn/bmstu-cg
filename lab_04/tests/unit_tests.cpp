#include <QImage>
#include <QPainter>
#include <QPoint>
#include <iostream>
#include <set>
#include <vector>
#include <string>
#include <fstream>
#include "geometry.h"

struct Pixel
{
    int x, y;
    bool operator<(const Pixel &other) const
    {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(const Pixel &other) const
    {
        return x == other.x && y == other.y;
    }
};

struct TestResult
{
    std::string name;
    std::string status;
    std::set<Pixel> expected;
    std::set<Pixel> drawn;
};

enum AlgoType
{
    CANONICAL,
    PARAM
};

struct TestConfig
{
    std::string name;
    AlgoType type;
    int a;
    int b;
    int points;
    std::set<Pixel> expected;
};

static void save_results_json(const std::vector<TestResult> &results, const std::string &filename);
static std::set<Pixel> get_pixels(QImage &img);

int main(void)
{
    QPoint center(6, 6);

    std::set<Pixel> ellipse_canonical = {
        {4, 5}, {4, 6}, {4, 7}, {5, 4}, {5, 8}, {6, 4}, 
        {6, 8}, {7, 4}, {7, 8}, {8, 5}, {8, 6}, {8, 7}
    };
    std::set<Pixel> ellipse_param = {
        {4, 4}, {4, 5}, {4, 6}, {4, 7}, {5, 4}, {5, 7}, 
        {6, 4}, {6, 7}, {6, 8}, {7, 4}, {7, 5}, {7, 6},
        {7, 7}, {8, 6}
    };

    std::vector<TestConfig> configs = {
        {"CANONICAL", CANONICAL, 2, 2, 0, ellipse_canonical},
        {"PARAM", PARAM, 2, 2, 20, ellipse_param}
    };

    std::vector<TestResult> results;
    int passed = 0;

    for (const auto &cfg : configs)
    {
        QImage canvas(12, 12, QImage::Format_ARGB32);
        canvas.fill(Qt::transparent);

        QPainter painter(&canvas);
        painter.setPen(Qt::black);

        if (cfg.type == CANONICAL)
            DrawEllipseCanonical(painter, center, cfg.a, cfg.b);
        else if (cfg.type == PARAM)
            DrawEllipseParametric(painter, center, cfg.a, cfg.b, cfg.points);

        painter.end();

        std::set<Pixel> drawn = get_pixels(canvas);
        bool ok = (drawn == cfg.expected);
        if (ok) 
            passed++;

        results.push_back({
            cfg.name,
            ok ? "PASSED" : "FAILED",
            cfg.expected,
            drawn
        });

        std::cout << cfg.name << ": " << (ok ? "OK" : "FAIL") << "\n";
    }

    save_results_json(results, "out/unit_tests_details.json");

    std::cout << "PASSED_COUNT: " << passed << "\n";
    std::cout << "FAILED_COUNT: " << (int)configs.size() - passed << "\n";

    return (passed == (int)configs.size()) ? 0 : 1;
}

static void save_results_json(const std::vector<TestResult> &results, const std::string &filename)
{
    std::ofstream f(filename);
    f << "[\n";
    for (size_t i = 0; i < results.size(); ++i)
    {
        const auto &r = results[i];
        f << "  {\n";
        f << "    \"name\": \"" << r.name << "\",\n";
        f << "    \"status\": \"" << r.status << "\",\n";
        
        f << "    \"expected_pixels\": [";
        bool first = true;
        for (const auto &p : r.expected)
        {
            if (!first) f << ", ";
            f << "[" << p.x << "," << p.y << "]";
            first = false;
        }
        f << "],\n";

        f << "    \"drawn_pixels\": [";
        first = true;
        for (const auto &p : r.drawn)
        {
            if (!first) f << ", ";
            f << "[" << p.x << "," << p.y << "]";
            first = false;
        }
        f << "]\n";
        
        f << "  }" << (i + 1 < results.size() ? "," : "") << "\n";
    }
    f << "]\n";
}

static std::set<Pixel> get_pixels(QImage &img)
{
    std::set<Pixel> res;
    for (int y = 0; y < img.height(); ++y)
    {
        for (int x = 0; x < img.width(); ++x)
            if (qAlpha(img.pixel(x, y)) > 0)
                res.insert({x, y});
    }
    return res;
}
#include <QImage>
#include <QPainter>
#include <QPoint>
#include <iostream>
#include <set>
#include <vector>
#include <string>
#include <fstream>
#include "geometry.h"

using Polygon = std::vector<QPoint>;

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

struct TestConfig
{
    std::string name;
    int width;
    int height;
    QColor color;
    std::vector<Polygon> polygons;
    std::set<Pixel> expected;
};

static void save_results_json(const std::vector<TestResult> &results, const std::string &filename);
static std::set<Pixel> get_pixels(QImage &img);

int main(void)
{
    std::set<Pixel> simple_square;
    for (int x = 2; x <= 5; x++)
        for (int y = 2; y <= 5; y++)
            simple_square.insert({x, y});

    std::set<Pixel> triangle = {
        {1, 6}, {2, 5}, {2, 6}, {3, 4}, {3, 5}, {3, 6}, {4, 3}, {4, 4}, {4, 5}, {4, 6},
        {5, 3}, {5, 4}, {5, 5}, {5, 6}, {6, 4}, {6, 5}, {6, 6}, {7, 5}, {7, 6}, {8, 6}
    };

    std::vector<TestConfig> configs = {
        {
            "SIMPLE_SQUARE",
            10, 10,
            QColor(0, 0, 0),
            {{{2, 2}, {2, 6}, {6, 6}, {6, 2}}},
            simple_square
        },
        {
            "TRIANGLE",
            10, 10,
            QColor(0, 0, 0),
            {{{5, 2}, {0, 7}, {10, 7}}},
            triangle
        }
    };

    std::vector<TestResult> results;
    int passed = 0;

    for (const auto &cfg : configs)
    {
        QImage canvas(cfg.width, cfg.height, QImage::Format_ARGB32);
        canvas.fill(Qt::transparent);

        QGraphicsPixmapItem *canvasItem = nullptr;
        FillPolygonScanline(canvas, cfg.polygons, cfg.color, false, nullptr, canvasItem);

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

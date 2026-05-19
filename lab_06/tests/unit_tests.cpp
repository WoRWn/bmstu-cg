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

struct TestConfig
{
    std::string name;
    int width;
    int height;
    QColor fillColor;
    QColor boundaryColor;
    QPoint seed;
    std::set<Pixel> expected;
};

static void save_results_json(const std::vector<TestResult> &results, const std::string &filename);
static std::set<Pixel> get_pixels(QImage &img, QColor color);

int main(void)
{
    std::set<Pixel> fill_square;
    for (int x = 1; x <= 4; x++)
        for (int y = 1; y <= 4; y++)
            fill_square.insert({x, y});

    std::set<Pixel> fill_triangle;
    fill_triangle = {{2, 1}, {3, 1}, {1, 2}, {2, 2}, {3, 2}, {4, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {4, 3}, {5, 3}};

    std::vector<TestConfig> configs = {
        {
            "FILL_SQUARE",
            10, 10,
            QColor(0, 0, 0),
            QColor(255, 255, 255),
            {2, 2},
            fill_square
        }
    };

    std::vector<TestResult> results;
    int passed = 0;

    for (const auto &cfg : configs)
    {
        QImage canvas(cfg.width, cfg.height, QImage::Format_ARGB32);
        canvas.fill(QColor(128, 128, 128));

        if (cfg.name == "FILL_SQUARE")
        {
            for (int x = 0; x <= 5; x++)
                canvas.setPixelColor(x, 0, cfg.boundaryColor);
            for (int x = 0; x <= 5; x++)
                canvas.setPixelColor(x, 5, cfg.boundaryColor);
            for (int y = 0; y <= 5; y++)
                canvas.setPixelColor(0, y, cfg.boundaryColor);
            for (int y = 0; y <= 5; y++)
                canvas.setPixelColor(5, y, cfg.boundaryColor);
        }

        QGraphicsPixmapItem *canvasItem = nullptr;
        SeedFillScanline(canvas, cfg.seed, cfg.fillColor, cfg.boundaryColor, false, nullptr, canvasItem);

        std::set<Pixel> drawn = get_pixels(canvas, cfg.fillColor);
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

static std::set<Pixel> get_pixels(QImage &img, QColor color)
{
    std::set<Pixel> res;
    for (int y = 0; y < img.height(); ++y)
    {
        for (int x = 0; x < img.width(); ++x)
            if (img.pixelColor(x, y) == color)
                res.insert({x, y});
    }
    return res;
}

#include "geometry.h"
#include <vector>
#include <QThread>
#include <QApplication>
#include <QPixmap>

struct StackEntry
{
    int x, y, x_left, x_right;
};

static bool isBoundary(const QImage &image, int x, int y, const QColor &boundaryColor);
static bool isFilled(const QImage &image, int x, int y, const QColor &fillColor);

void SeedFillScanline(
    QImage &image,
    QPoint seed,
    QColor fillColor,
    QColor boundaryColor,
    bool withDelay,
    QGraphicsScene *scene,
    QGraphicsPixmapItem *&canvasItem
)
{
    int width = image.width();
    int height = image.height();

    std::vector<StackEntry> stack;
    stack.push_back({seed.x(), seed.y(), -1, -1});

    while (!stack.empty())
    {
        StackEntry entry = stack.back();
        stack.pop_back();

        int x = entry.x;
        int y = entry.y;

        if (y < 0 || y >= height)
            continue;
        if (isBoundary(image, x, y, boundaryColor) || isFilled(image, x, y, fillColor))
            continue;

        image.setPixelColor(x, y, fillColor);
        int x_start = x;
        x++;

        while (x < width && !isBoundary(image, x, y, boundaryColor) && !isFilled(image, x, y, fillColor))
        {
            image.setPixelColor(x, y, fillColor);
            x++;
        }
        int x_right = x - 1;

        x = x_start;
        x--;

        while (x >= 0 && !isBoundary(image, x, y, boundaryColor) && !isFilled(image, x, y, fillColor))
        {
            image.setPixelColor(x, y, fillColor);
            x--;
        }
        int x_left = x + 1;

        if (withDelay)
        {
            QPixmap pixmap = QPixmap::fromImage(image);
            if (canvasItem)
                canvasItem->setPixmap(pixmap);
            else
                canvasItem = scene->addPixmap(pixmap);
            QApplication::processEvents();
            QThread::msleep(2);
        }

        x = x_left;
        int y_up = y + 1;
        if (y_up < height)
        {
            x = x_left;
            while (x < x_right)
            {
                int flag = 0;
                while (x < x_right && !isBoundary(image, x, y_up, boundaryColor) && !isFilled(image, x, y_up, fillColor))
                {
                    flag = 1;
                    x++;
                }

                if (flag)
                {
                    if (x == x_right && !isBoundary(image, x, y_up, boundaryColor) && !isFilled(image, x, y_up, fillColor))
                        stack.push_back({x, y_up, x_left, x_right});
                    else
                        stack.push_back({x - 1, y_up, x_left, x_right});
                    flag = 0;
                }

                int x_enter = x;
                while (x < x_right && (isBoundary(image, x, y_up, boundaryColor) || isFilled(image, x, y_up, fillColor)))
                    x++;

                if (x == x_enter)
                    x++;
            }
        }

        x = x_left;
        int y_down = y - 1;
        if (y_down >= 0)
        {
            x = x_left;
            while (x < x_right)
            {
                int flag = 0;
                while (x < x_right && !isBoundary(image, x, y_down, boundaryColor) && !isFilled(image, x, y_down, fillColor))
                {
                    flag = 1;
                    x++;
                }

                if (flag)
                {
                    if (x == x_right && !isBoundary(image, x, y_down, boundaryColor) && !isFilled(image, x, y_down, fillColor))
                        stack.push_back({x, y_down, x_left, x_right});
                    else
                        stack.push_back({x - 1, y_down, x_left, x_right});
                    flag = 0;
                }

                int x_enter = x;
                while (x < x_right && (isBoundary(image, x, y_down, boundaryColor) || isFilled(image, x, y_down, fillColor)))
                    x++;

                if (x == x_enter)
                    x++;
            }
        }
    }
}

static bool isBoundary(const QImage &image, int x, int y, const QColor &boundaryColor)
{
    if (x < 0 || y < 0 || x >= image.width() || y >= image.height())
        return true;
    return image.pixelColor(x, y) == boundaryColor;
}

static bool isFilled(const QImage &image, int x, int y, const QColor &fillColor)
{
    if (x < 0 || y < 0 || x >= image.width() || y >= image.height())
        return true;
    return image.pixelColor(x, y) == fillColor;
}

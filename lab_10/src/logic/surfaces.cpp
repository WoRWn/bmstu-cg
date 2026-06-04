#include "surfaces.h"
#include <cmath>
#include <stdexcept>

SurfaceManager& SurfaceManager::instance() 
{
    static SurfaceManager instance;
    return instance;
}

const Surface& SurfaceManager::getSurface(int index) const 
{
    if (index < 0 || index >= static_cast<int>(surfaces.size())) 
        throw std::out_of_range("Surface index out of range");
    return surfaces[index];
}

SurfaceManager::SurfaceManager() 
{
    using FuncVec = std::vector<std::function<double(double, double)>>;

    surfaces.emplace_back("Параболоид (z = x² + y²)", FuncVec{paraboloid}, -3, 3, -3, 3);
    surfaces.emplace_back("Седло (z = x² - y²)", FuncVec{saddle}, -4, 4, -4, 4);
    surfaces.emplace_back("Волна (z = sin(x)·cos(y))", FuncVec{wave}, -10, 10, -10, 10);
    surfaces.emplace_back("Конус (z = √(x² + y²))", FuncVec{cone}, -5, 5, -5, 5);
    surfaces.emplace_back("Рябь (z = sin(√(x² + y²)))", FuncVec{ripple}, -10, 10, -10, 10);
    surfaces.emplace_back("Гора (z = 5·exp(-0.1(x²+y²)))", FuncVec{mountain}, -10, 10, -10, 10);
}

double SurfaceManager::paraboloid(double x, double z) 
{
    return 0.3 * (x * x + z * z);
}

double SurfaceManager::saddle(double x, double z) 
{
    return 0.2 * (x * x - z * z);
}

double SurfaceManager::wave(double x, double z) 
{
    return sin(x) * cos(z);
}

double SurfaceManager::cone(double x, double z) 
{
    return sqrt(x * x + z * z);
}

double SurfaceManager::ripple(double x, double z) 
{
    double r = sqrt(x * x + z * z);
    return sin(r);
}

double SurfaceManager::mountain(double x, double z) 
{
    return 5.0 * exp(-0.1 * (x * x + z * z));
}
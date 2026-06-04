#ifndef SURFACES_H
#define SURFACES_H

#include <QString>
#include <functional>
#include <vector>

struct Surface 
{
    QString name;
    std::vector<std::function<double(double, double)>> functions;
    double xMin, xMax;
    double zMin, zMax;
    
    Surface(const QString& name, std::vector<std::function<double(double, double)>> functions, double xMin, double xMax, double zMin, double zMax)
        : name(name), functions(functions), xMin(xMin), xMax(xMax), zMin(zMin), zMax(zMax) {}
};

class SurfaceManager 
{
public:
    static SurfaceManager& instance();
    
    const std::vector<Surface>& getSurfaces() const { return surfaces; }
    const Surface& getSurface(int index) const;
    int getSurfaceCount() const { return static_cast<int>(surfaces.size()); }
    
private:
    SurfaceManager();
    std::vector<Surface> surfaces;
    
    static double paraboloid(double x, double z);
    static double saddle(double x, double z);
    static double wave(double x, double z);
    static double cone(double x, double z);
    static double ripple(double x, double z);
    static double mountain(double x, double z);
};

#endif
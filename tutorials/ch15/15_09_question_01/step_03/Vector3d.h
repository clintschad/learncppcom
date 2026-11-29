#ifndef VECTOR3D_H
#define VECTOR3D_H

#include "Point3d.h" // for Point3d::moveByVector declaration

class Vector3d
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Vector3d(double x, double y, double z);

    void print() const;

    // Give just function access to member variables
    friend void Point3d::moveByVector(const Vector3d& v); 
};

#endif


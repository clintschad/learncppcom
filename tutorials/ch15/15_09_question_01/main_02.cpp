#include <iostream>

class Vector3d; // forward declaration needed for moveByVector declaration in Point3d class

class Point3d
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Point3d(double x, double y, double z)
        : m_x{x}, m_y{y}, m_z{z}
    {}

    void print() const
    { std::cout << "Point(" << m_x << ", " << m_y << ", " << m_z << ")\n"; }

    // Since Vector3d hasn't been defined yet, can only forward declare. Must move
    // definition after Vector3d definition and thus outside class.
    void moveByVector(const Vector3d& v); 
};

class Vector3d
{
private:
    double m_x{};
    double m_y{};
    double m_z{};

public:
    Vector3d(double x, double y, double z)
	: m_x{x}, m_y{y}, m_z{z}
    {}

    void print() const
    { std::cout << "Vector(" << m_x << ", " << m_y << ", " << m_z << ")\n"; }

    // Give just function access to member variables
    friend void Point3d::moveByVector(const Vector3d& v); 
};

// Now that Vector3d is defined, can now define moveByVector function
void Point3d::moveByVector(const Vector3d& v)
{   // This function works as a friend of class Vector3d
    m_x += v.m_x;
    m_y += v.m_y;
    m_z += v.m_z;
}


int main()
{
    Point3d p { 1.0, 2.0, 3.0 };
    Vector3d v { 2.0, 2.0, -3.0 };

    p.print();
    p.moveByVector(v);
    p.print();

    return 0;
}


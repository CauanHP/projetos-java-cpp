#pragma once

#include <vector>

struct Vec3 {
    float x, y, z;
    
    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    
    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator*(float scalar) const;
    float dot(const Vec3& other) const;
    Vec3 cross(const Vec3& other) const;
    float length() const;
    Vec3 normalize() const;
};

struct Ray {
    Vec3 origin;
    Vec3 direction;
    
    Ray(const Vec3& origin, const Vec3& direction)
        : origin(origin), direction(direction) {}
};

struct Sphere {
    Vec3 center;
    float radius;
    Vec3 color;
    
    Sphere(const Vec3& center, float radius, const Vec3& color)
        : center(center), radius(radius), color(color) {}
};

class RayTracer {
public:
    RayTracer(int width, int height);
    
    bool intersect(const Ray& ray, const Sphere& sphere, float& t) const;
    Vec3 trace(const Ray& ray, const std::vector<Sphere>& spheres) const;
    void render(const std::vector<Sphere>& spheres);
    
private:
    int width_, height_;
    Vec3 camera_;
    Vec3 light_;
};




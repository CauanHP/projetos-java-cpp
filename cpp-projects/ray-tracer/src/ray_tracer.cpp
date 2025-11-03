#include "ray_tracer.h"
#include <iostream>
#include <cmath>
#include <algorithm>

Vec3 Vec3::operator+(const Vec3& other) const {
    return Vec3(x + other.x, y + other.y, z + other.z);
}

Vec3 Vec3::operator-(const Vec3& other) const {
    return Vec3(x - other.x, y - other.y, z - other.z);
}

Vec3 Vec3::operator*(float scalar) const {
    return Vec3(x * scalar, y * scalar, z * scalar);
}

float Vec3::dot(const Vec3& other) const {
    return x * other.x + y * other.y + z * other.z;
}

Vec3 Vec3::cross(const Vec3& other) const {
    return Vec3(y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x);
}

float Vec3::length() const {
    return std::sqrt(x * x + y * y + z * z);
}

Vec3 Vec3::normalize() const {
    float len = length();
    if (len == 0) return Vec3(0, 0, 0);
    return *this * (1.0f / len);
}

RayTracer::RayTracer(int width, int height)
    : width_(width), height_(height),
      camera_(Vec3(0, 0, -5)), light_(Vec3(2, 2, -2)) {
}

bool RayTracer::intersect(const Ray& ray, const Sphere& sphere, float& t) const {
    Vec3 oc = ray.origin - sphere.center;
    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - sphere.radius * sphere.radius;
    float discriminant = b * b - 4 * a * c;
    
    if (discriminant < 0) {
        return false;
    }
    
    t = (-b - std::sqrt(discriminant)) / (2.0f * a);
    return t > 0;
}

Vec3 RayTracer::trace(const Ray& ray, const std::vector<Sphere>& spheres) const {
    float closestT = std::numeric_limits<float>::max();
    Vec3 color(0, 0, 0);
    
    for (const auto& sphere : spheres) {
        float t;
        if (intersect(ray, sphere, t) && t < closestT) {
            closestT = t;
            Vec3 hitPoint = ray.origin + ray.direction * t;
            Vec3 normal = (hitPoint - sphere.center).normalize();
            Vec3 toLight = (light_ - hitPoint).normalize();
            
            float intensity = std::max(0.0f, normal.dot(toLight));
            color = sphere.color * intensity;
        }
    }
    
    return color;
}

void RayTracer::render(const std::vector<Sphere>& spheres) {
    std::cout << "P3\n" << width_ << " " << height_ << "\n255\n";
    
    float aspect = (float)width_ / height_;
    
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            float u = (2.0f * x / width_ - 1.0f) * aspect;
            float v = 1.0f - 2.0f * y / height_;
            
            Vec3 dir = Vec3(u, v, 1.0f).normalize();
            Ray ray(camera_, dir);
            
            Vec3 color = trace(ray, spheres);
            
            int r = (int)(std::min(1.0f, color.x) * 255);
            int g = (int)(std::min(1.0f, color.y) * 255);
            int b = (int)(std::min(1.0f, color.z) * 255);
            
            std::cout << r << " " << g << " " << b << "\n";
        }
    }
}




#include "ray_tracer.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Real-Time Ray Tracer ===\n\n";
    
    RayTracer tracer(640, 480);
    
    // Create scene with spheres
    std::vector<Sphere> spheres = {
        Sphere(Vec3(0, 0, 0), 1.0f, Vec3(1, 0, 0)),      // Red sphere
        Sphere(Vec3(2, 0, 0), 0.5f, Vec3(0, 1, 0)),      // Green sphere
        Sphere(Vec3(-2, 0, 0), 0.5f, Vec3(0, 0, 1)),     // Blue sphere
    };
    
    std::cout << "Rendering scene with " << spheres.size() << " spheres...\n";
    tracer.render(spheres);
    
    std::cout << "\nRendering complete!\n";
    std::cout << "Save output to file and view with PPM viewer\n";
    
    return 0;
}




# Real-Time Ray Tracer

Ray tracer em tempo real com rendering de esferas, iluminação e intersecção de raios.

## Características

- **Ray-Sphere Intersection** - Intersecção precisa de raios e esferas
- **Phong Shading** - Modelo de iluminação simples
- **Multiple Objects** - Suporte a múltiplos objetos
- **PPM Output** - Formato de imagem PPM
- **Clean Math** - Implementação matemática vetorial

## Como compilar e executar

```bash
mkdir build && cd build
cmake ..
make
./ray_tracer > output.ppm
```

## Visualizar

Use qualquer visualizador PPM ou converta para PNG:
```bash
convert output.ppm output.png
```

## Uso

```cpp
RayTracer tracer(640, 480);

std::vector<Sphere> spheres = {
    Sphere(Vec3(0, 0, 0), 1.0f, Vec3(1, 0, 0))
};

tracer.render(spheres);
```

## Tecnologias

- C++17
- CMake
- Vector Math
- Ray Tracing Algorithms

## Algoritmo

- Ray casting from camera
- Ray-sphere intersection test
- Lambertian shading
- PPM image output




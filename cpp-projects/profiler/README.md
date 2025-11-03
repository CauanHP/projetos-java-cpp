# CPU Profiler & Analysis Tool

Ferramenta de profiling de CPU com tracking de tempo, contagem de chamadas e relatórios detalhados.

## Características

- **High-Resolution Timing** - Precisão de microssegundos
- **Auto Profiling** - RAII para profiling automático
- **Call Counting** - Contagem de chamadas
- **Detailed Reports** - Relatórios formatados
- **Zero Overhead** - Mínimo overhead quando desabilitado

## Como compilar

```bash
mkdir build && cd build
cmake ..
make
./profiler
```

## Uso Manual

```cpp
Profiler profiler;

profiler.start("function_name");
// ... code to profile
profiler.stop("function_name");

profiler.printReport();
```

## Uso Automático (RAII)

```cpp
{
    AutoProfiler autoProfiler(profiler, "scope_name");
    // ... code to profile
    // Automatically stops when out of scope
}
```

## Relatório

O relatório mostra:
- Total de chamadas
- Tempo total acumulado
- Tempo médio por chamada
- Ordenação por tempo total

## Tecnologias

- C++17
- CMake
- chrono
- RAII

## Casos de Uso

- Performance benchmarking
- Bottleneck identification
- Optimization tracking
- Code profiling




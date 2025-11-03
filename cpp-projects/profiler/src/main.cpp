#include "profiler.h"
#include <thread>
#include <vector>
#include <algorithm>
#include <random>

void expensiveOperation() {
    std::vector<int> data(10000);
    std::iota(data.begin(), data.end(), 0);
    std::sort(data.begin(), data.end());
}

void matrixMultiply() {
    const int size = 100;
    std::vector<std::vector<int>> a(size, std::vector<int>(size, 1));
    std::vector<std::vector<int>> b(size, std::vector<int>(size, 2));
    std::vector<std::vector<int>> result(size, std::vector<int>(size, 0));
    
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            for (int k = 0; k < size; ++k) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void randomOperation() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(1, 100);
    
    int sum = 0;
    for (int i = 0; i < 10000; ++i) {
        sum += dis(gen);
    }
}

int main() {
    std::cout << "=== CPU Profiler Demo ===\n\n";
    
    Profiler profiler;
    
    std::cout << "Running expensive operations...\n";
    
    for (int i = 0; i < 100; ++i) {
        profiler.start("sort_operation");
        expensiveOperation();
        profiler.stop("sort_operation");
    }
    
    for (int i = 0; i < 10; ++i) {
        profiler.start("matrix_multiply");
        matrixMultiply();
        profiler.stop("matrix_multiply");
    }
    
    for (int i = 0; i < 50; ++i) {
        AutoProfiler autoProfiler(profiler, "random_operation");
        randomOperation();
    }
    
    std::cout << "Profiling complete. Report will be printed on exit.\n";
    
    return 0;
}




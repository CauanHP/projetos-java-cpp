#include "neural_network.h"
#include <iostream>
#include <vector>

using namespace nn;

int main() {
    std::cout << "=== Neural Network Inference Engine ===\n\n";
    
    // Create neural network: 2 inputs -> 4 hidden -> 1 output
    NeuralNetwork network({2, 4, 1});
    
    // Training data: XOR problem
    std::vector<std::vector<float>> inputs = {
        {0, 0}, {0, 1}, {1, 0}, {1, 1}
    };
    
    std::vector<std::vector<float>> targets = {
        {0}, {1}, {1}, {0}
    };
    
    std::cout << "Training neural network on XOR problem...\n";
    network.train(inputs, targets, 1000, 0.01f);
    
    std::cout << "\n=== Predictions ===\n";
    for (const auto& input : inputs) {
        auto prediction = network.predict(input);
        std::cout << "Input [" << input[0] << ", " << input[1] 
                  << "] -> " << prediction[0] << "\n";
    }
    
    return 0;
}




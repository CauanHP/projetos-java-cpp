#include "neural_network.h"
#include <random>
#include <cmath>
#include <iostream>
#include <algorithm>

namespace nn {

Layer::Layer(size_t inputSize, size_t outputSize)
    : inputSize_(inputSize), outputSize_(outputSize) {
    weights_.resize(outputSize);
    for (auto& row : weights_) {
        row.resize(inputSize);
    }
    biases_.resize(outputSize);
    initializeWeights();
}

void Layer::initializeWeights() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::normal_distribution<float> dist(0.0f, 0.1f);
    
    for (auto& row : weights_) {
        for (auto& w : row) {
            w = dist(gen);
        }
    }
    
    for (auto& b : biases_) {
        b = dist(gen);
    }
}

std::vector<float> Layer::forward(const std::vector<float>& input) {
    lastInput_ = input;
    std::vector<float> output(outputSize_);
    
    for (size_t i = 0; i < outputSize_; ++i) {
        float sum = 0.0f;
        for (size_t j = 0; j < inputSize_; ++j) {
            sum += weights_[i][j] * input[j];
        }
        output[i] = relu(sum + biases_[i]);
    }
    
    return output;
}

std::vector<float> Layer::backward(const std::vector<float>& gradient) {
    std::vector<float> outputGradient(inputSize_);
    
    for (size_t j = 0; j < inputSize_; ++j) {
        float sum = 0.0f;
        for (size_t i = 0; i < outputSize_; ++i) {
            sum += weights_[i][j] * gradient[i];
        }
        outputGradient[j] = sum;
    }
    
    // Update weights and biases (simplified SGD)
    const float lr = 0.01f;
    for (size_t i = 0; i < outputSize_; ++i) {
        for (size_t j = 0; j < inputSize_; ++j) {
            weights_[i][j] -= lr * lastInput_[j] * gradient[i];
        }
        biases_[i] -= lr * gradient[i];
    }
    
    return outputGradient;
}

float Layer::relu(float x) const {
    return std::max(0.0f, x);
}

NeuralNetwork::NeuralNetwork(const std::vector<size_t>& architecture) {
    for (size_t i = 0; i < architecture.size() - 1; ++i) {
        layers_.emplace_back(
            std::make_unique<Layer>(architecture[i], architecture[i + 1])
        );
    }
}

std::vector<float> NeuralNetwork::predict(const std::vector<float>& input) {
    std::vector<float> current = input;
    
    for (auto& layer : layers_) {
        current = layer->forward(current);
    }
    
    return current;
}

void NeuralNetwork::train(const std::vector<std::vector<float>>& inputs,
                         const std::vector<std::vector<float>>& targets,
                         size_t epochs,
                         float learningRate) {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    for (size_t epoch = 0; epoch < epochs; ++epoch) {
        float totalLoss = 0.0f;
        
        for (size_t i = 0; i < inputs.size(); ++i) {
            std::vector<float> prediction = predict(inputs[i]);
            float loss = mse(prediction, targets[i]);
            totalLoss += loss;
            
            // Backward pass (simplified)
            std::vector<float> gradient = mseGradient(prediction, targets[i]);
            for (auto it = layers_.rbegin(); it != layers_.rend(); ++it) {
                gradient = (*it)->backward(gradient);
            }
        }
        
        float avgLoss = totalLoss / inputs.size();
        if (epoch % 100 == 0) {
            std::cout << "Epoch " << epoch << ", Loss: " << avgLoss << std::endl;
        }
    }
}

float NeuralNetwork::mse(const std::vector<float>& predicted,
                        const std::vector<float>& target) {
    float sum = 0.0f;
    for (size_t i = 0; i < predicted.size(); ++i) {
        float diff = predicted[i] - target[i];
        sum += diff * diff;
    }
    return sum / predicted.size();
}

std::vector<float> NeuralNetwork::mseGradient(const std::vector<float>& predicted,
                                              const std::vector<float>& target) {
    std::vector<float> gradient(predicted.size());
    for (size_t i = 0; i < predicted.size(); ++i) {
        gradient[i] = 2.0f * (predicted[i] - target[i]) / predicted.size();
    }
    return gradient;
}

void NeuralNetwork::addLayer(size_t size) {
    size_t inputSize = layers_.empty() ? 1 : layers_.back()->getOutputSize();
    layers_.emplace_back(std::make_unique<Layer>(inputSize, size));
}

} // namespace nn




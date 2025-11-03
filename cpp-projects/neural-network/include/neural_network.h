#pragma once

#include <vector>
#include <functional>
#include <memory>

namespace nn {

class Layer {
public:
    Layer(size_t inputSize, size_t outputSize);
    
    std::vector<float> forward(const std::vector<float>& input);
    std::vector<float> backward(const std::vector<float>& gradient);
    
    size_t getInputSize() const { return inputSize_; }
    size_t getOutputSize() const { return outputSize_; }

private:
    size_t inputSize_;
    size_t outputSize_;
    std::vector<std::vector<float>> weights_;
    std::vector<float> biases_;
    
    std::vector<float> lastInput_;
    
    void initializeWeights();
    float relu(float x) const;
};

class NeuralNetwork {
public:
    NeuralNetwork(const std::vector<size_t>& architecture);
    
    std::vector<float> predict(const std::vector<float>& input);
    void train(const std::vector<std::vector<float>>& inputs,
               const std::vector<std::vector<float>>& targets,
               size_t epochs,
               float learningRate);
    
    void addLayer(size_t size);
    size_t getLayerCount() const { return layers_.size(); }

private:
    std::vector<std::unique_ptr<Layer>> layers_;
    
    float mse(const std::vector<float>& predicted, const std::vector<float>& target);
    std::vector<float> mseGradient(const std::vector<float>& predicted, const std::vector<float>& target);
};

} // namespace nn




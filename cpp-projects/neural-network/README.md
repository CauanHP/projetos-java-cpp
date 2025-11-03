# Neural Network Inference Engine

Engine de inferência de redes neurais com backpropagation, ReLU e treinamento SGD.

## Características

- **Multi-layer** - Suporte a múltiplas camadas
- **Backpropagation** - Algoritmo de treinamento completo
- **ReLU Activation** - Função de ativação ReLU
- **SGD Optimizer** - Gradiente descendente estocástico
- **Flexible Architecture** - Arquitetura configurável

## Como compilar

```bash
mkdir build && cd build
cmake ..
make
./neural_network
```

## Arquitetura

- Camadas: Input -> Hidden -> Output
- Ativação: ReLU
- Loss: MSE
- Otimizador: SGD

## Uso

```cpp
NeuralNetwork network({2, 4, 1}); // 2 inputs, 4 hidden, 1 output

network.train(inputs, targets, 1000, 0.01f);
auto prediction = network.predict(input);
```

## Tecnologias

- C++17
- CMake
- Eigen3 (opcional)




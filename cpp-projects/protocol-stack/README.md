# Network Protocol Stack

Implementação de stack de protocolos de rede com encapsulamento/desencapsulamento de pacotes.

## Características

- **Multi-layer** - Application, Transport, Network
- **Encapsulation** - Adição de headers
- **Decapsulation** - Remoção de headers
- **Packet Processing** - Processamento por camada
- **Protocol Abstraction** - Abstração de protocolos

## Como compilar

```bash
mkdir build && cd build
cmake ..
make
./protocol_stack
```

## Camadas

- **Application Layer** - Cabeçalho de aplicação
- **Transport Layer** - Cabeçalho tipo TCP
- **Network Layer** - Cabeçalho tipo IP

## Uso

```cpp
ProtocolStack stack;

Packet packet(payload);
stack.send(packet);

stack.receive(rawData);
```

## Tecnologias

- C++17
- CMake
- Virtual Functions

## Casos de Uso

- Network simulation
- Protocol development
- Stack testing
- Educational purposes




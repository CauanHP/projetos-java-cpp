# Reactive Stream Processor

Processador de streams reativo com operações funcionais assíncronas e backpressure.

## Características

- **Non-blocking** - Operações assíncronas
- **Reactive Streams** - Implementação Flow API
- **Functional Operations** - Map, filter, reduce
- **Backpressure** - Controle de demanda
- **Thread Pool** - Pool de threads configurável

## Como executar

```bash
mvn clean compile exec:java -Dexec.mainClass="com.advanced.reactive.ReactiveDemo"
```

## Operações

- `map(item, mapper)` - Transformação
- `filter(item, predicate)` - Filtragem
- `process(item, processor)` - Processamento
- `count(items)` - Contagem

## Uso

```java
StreamProcessor<Integer> processor = new StreamProcessor<>();

// Map
CompletableFuture<Integer> result = processor.map(5, x -> x * 2);

// Filter
CompletableFuture<Integer> filtered = processor.filter(10, x -> x > 5);
```

## Tecnologias

- Java 17
- Flow API
- CompletableFuture
- Functional Interfaces




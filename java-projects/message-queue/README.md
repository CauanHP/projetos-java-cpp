# Distributed Message Queue

Fila de mensagens distribuída com suporte a tópicos, pub/sub e consumo assíncrono.

## Características

- **Topic-based** - Organização por tópicos
- **Pub/Sub Model** - Publicação e subscrição
- **Async Consumption** - Consumo assíncrono
- **Thread-safe** - Seguro para uso concorrente
- **Blocking/non-blocking** - Múltiplos modos de consumo

## Como executar

```bash
mvn clean compile exec:java -Dexec.mainClass="com.advanced.queue.QueueDemo"
```

## Uso

```java
MessageQueue queue = new MessageQueue();

// Subscribe
queue.subscribe("topic", message -> System.out.println(message));

// Publish
queue.publish("topic", "data");

// Consume with timeout
CompletableFuture<Message> future = queue.consume("topic", 5000);
```

## Tecnologias

- Java 17
- LinkedBlockingQueue
- CompletableFuture
- ConcurrentHashMap




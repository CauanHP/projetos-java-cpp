# Real-Time Analytics Engine

Motor de analytics em tempo real com janelas deslizantes, agregação contínua e métricas estatísticas.

## Características

- **Sliding Window** - Janelas deslizantes para análise temporal
- **Real-time Aggregation** - Agregação contínua de dados
- **Statistical Metrics** - Média, min, max, soma, contagem
- **Memory Efficient** - Fila circular com limite de tamanho
- **Multi-threaded** - Processamento paralelo seguro

## Como executar

```bash
mvn clean compile exec:java -Dexec.mainClass="com.advanced.analytics.AnalyticsDemo"
```

## Métricas Suportadas

- Contagem de eventos
- Soma acumulada
- Média aritmética
- Valor mínimo
- Valor máximo

## Uso

```java
AggregationEngine engine = new AggregationEngine();

// Ingest data
engine.addMetric("requests_per_second", 150.5);

// Get snapshot
MetricsSnapshot snapshot = engine.getSnapshot("requests_per_second");

// Start reporting
engine.startReporting(5000);
```

## Tecnologias

- Java 17
- ArrayBlockingQueue
- ScheduledExecutorService
- Jackson
- Commons Math




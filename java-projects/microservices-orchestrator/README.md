# Microservices Orchestration System

Sistema de orquestração de microserviços com service discovery, workflow execution e load balancing.

## Características

- **Service Registry** - Descoberta automática de serviços
- **Workflow Orchestrator** - Execução de workflows complexos
- **Load Balancing** - Distribuição round-robin
- **Async Execution** - Execução assíncrona com CompletableFuture
- **Multi-threading** - Suporte a execução paralela

## Como executar

```bash
mvn clean compile exec:java -Dexec.mainClass="com.advanced.orchestrator.OrchestratorDemo"
```

## Arquitetura

```
Service Registry
    ↓
Workflow Orchestrator
    ↓
Service Instances
    ↓
Execution Results
```

## Tecnologias

- Java 17
- Netty
- CompletableFuture
- ConcurrentHashMap
- Maven

## Uso

```java
ServiceRegistry registry = new ServiceRegistry();
registry.register("service-name", instance);

WorkflowOrchestrator orchestrator = new WorkflowOrchestrator(registry);
CompletableFuture<WorkflowResult> future = orchestrator.execute(workflow);
```




# JIT Compiler

Compilador JIT (Just-In-Time) com cache de métodos compilados e otimização de código.

## Características

- **Lazy Compilation** - Compilação sob demanda
- **Method Caching** - Cache de métodos compilados
- **AST-based** - Árvore sintática abstrata
- **Expression Evaluation** - Avaliação de expressões

## Como executar

```bash
mvn clean compile exec:java -Dexec.mainClass="com.advanced.jit.JITDemo"
```

## Arquitetura

```
AST Nodes
    ↓
JIT Compiler
    ↓
Compiled Methods
    ↓
Execution Cache
```

## Uso

```java
JITCompiler jit = new JITCompiler();

AST expr = new AST.Add(new AST.Literal(10), new AST.Literal(20));
CompiledMethod method = jit.compile("method1", expr);
int result = method.invoke();
```

## Tecnologias

- Java 17
- AST Implementation
- Method Caching
- Lazy Evaluation




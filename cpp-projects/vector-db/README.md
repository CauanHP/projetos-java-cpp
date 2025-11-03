# Vector Database

Banco de dados vetorial para armazenamento e busca de embeddings com múltiplas métricas de similaridade.

## Características

- **Vector Storage** - Armazenamento eficiente de vetores
- **Dot Product Search** - Busca por produto escalar
- **Cosine Similarity** - Similaridade cosseno
- **Top-K Search** - Retorna os K melhores resultados
- **Fast Lookup** - Hash map para acesso rápido

## Como compilar

```bash
mkdir build && cd build
cmake ..
make
./vector_db
```

## Métricas de Similaridade

- **Dot Product** - Produto escalar
- **Cosine Similarity** - Similaridade cosseno normalizada

## Uso

```cpp
VectorDatabase db;

db.insert("id1", {1.0f, 2.0f, 3.0f});
auto results = db.search(query, 5); // Top 5
auto cosineResults = db.searchCosine(query, 5);
```

## Tecnologias

- C++17
- CMake
- STL Containers

## Casos de Uso

- Semantic search
- Recommendation systems
- Document similarity
- Image search




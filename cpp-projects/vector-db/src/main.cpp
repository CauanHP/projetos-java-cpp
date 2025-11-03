#include "vector_database.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Vector Database Demo ===\n\n";
    
    VectorDatabase db;
    
    // Insert some vectors (embeddings)
    db.insert("doc1", {1.0f, 0.0f, 0.0f});
    db.insert("doc2", {0.0f, 1.0f, 0.0f});
    db.insert("doc3", {0.0f, 0.0f, 1.0f});
    db.insert("doc4", {0.7f, 0.7f, 0.0f});
    
    std::cout << "Inserted " << db.size() << " vectors\n\n";
    
    // Search using dot product
    std::cout << "=== Dot Product Search ===\n";
    std::vector<float> query = {1.0f, 0.0f, 0.0f};
    auto results = db.search(query, 3);
    
    for (const auto& result : results) {
        std::cout << "ID: " << result.id << ", Score: " << result.score << "\n";
    }
    
    // Search using cosine similarity
    std::cout << "\n=== Cosine Similarity Search ===\n";
    auto cosineResults = db.searchCosine(query, 3);
    
    for (const auto& result : cosineResults) {
        std::cout << "ID: " << result.id << ", Similarity: " << result.score << "\n";
    }
    
    return 0;
}




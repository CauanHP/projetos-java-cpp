#include "vector_database.h"
#include <algorithm>
#include <cmath>
#include <iostream>

float Vector::dotProduct(const Vector& other) const {
    float sum = 0.0f;
    for (size_t i = 0; i < data.size(); ++i) {
        sum += data[i] * other.data[i];
    }
    return sum;
}

float Vector::magnitude() const {
    float sum = 0.0f;
    for (float val : data) {
        sum += val * val;
    }
    return std::sqrt(sum);
}

float Vector::cosineSimilarity(const Vector& other) const {
    float dot = dotProduct(other);
    float mag1 = magnitude();
    float mag2 = other.magnitude();
    
    if (mag1 == 0.0f || mag2 == 0.0f) {
        return 0.0f;
    }
    
    return dot / (mag1 * mag2);
}

void VectorDatabase::insert(const std::string& id, const std::vector<float>& vector) {
    vectors_.emplace(id, Vector(id, vector));
}

std::vector<SearchResult> VectorDatabase::search(const std::vector<float>& query,
                                                 size_t topK) const {
    Vector queryVec("query", query);
    std::vector<SearchResult> results;
    
    for (const auto& [id, vec] : vectors_) {
        float score = queryVec.dotProduct(vec);
        results.push_back({id, score});
    }
    
    std::sort(results.begin(), results.end());
    
    if (topK > 0 && topK < results.size()) {
        results.resize(topK);
    }
    
    return results;
}

std::vector<SearchResult> VectorDatabase::searchCosine(const std::vector<float>& query,
                                                       size_t topK) const {
    Vector queryVec("query", query);
    std::vector<SearchResult> results;
    
    for (const auto& [id, vec] : vectors_) {
        float similarity = queryVec.cosineSimilarity(vec);
        results.push_back({id, similarity});
    }
    
    std::sort(results.begin(), results.end());
    
    if (topK > 0 && topK < results.size()) {
        results.resize(topK);
    }
    
    return results;
}

bool VectorDatabase::remove(const std::string& id) {
    return vectors_.erase(id) > 0;
}




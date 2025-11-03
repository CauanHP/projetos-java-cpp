#pragma once

#include <vector>
#include <string>
#include <memory>
#include <unordered_map>

struct Vector {
    std::vector<float> data;
    std::string id;
    
    Vector(const std::string& id, const std::vector<float>& data)
        : id(id), data(data) {}
    
    float dotProduct(const Vector& other) const;
    float magnitude() const;
    float cosineSimilarity(const Vector& other) const;
};

struct SearchResult {
    std::string id;
    float score;
    
    bool operator<(const SearchResult& other) const {
        return score > other.score; // Higher score = better
    }
};

class VectorDatabase {
public:
    void insert(const std::string& id, const std::vector<float>& vector);
    std::vector<SearchResult> search(const std::vector<float>& query, 
                                     size_t topK) const;
    std::vector<SearchResult> searchCosine(const std::vector<float>& query, 
                                           size_t topK) const;
    bool remove(const std::string& id);
    size_t size() const { return vectors_.size(); }
    
private:
    std::unordered_map<std::string, Vector> vectors_;
};




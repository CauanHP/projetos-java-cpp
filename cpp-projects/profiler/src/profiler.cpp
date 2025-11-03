#include "profiler.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <vector>

Profiler::Profiler() {
}

Profiler::~Profiler() {
    printReport();
}

void Profiler::start(const std::string& name) {
    activeSessions_[name] = Clock::now();
}

void Profiler::stop(const std::string& name) {
    auto it = activeSessions_.find(name);
    if (it == activeSessions_.end()) {
        return;
    }
    
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(
        Clock::now() - it->second
    );
    
    profilingData_[name].name = name;
    profilingData_[name].duration += duration.count();
    profilingData_[name].callCount++;
    
    activeSessions_.erase(it);
}

ProfileData Profiler::getData(const std::string& name) const {
    auto it = profilingData_.find(name);
    if (it != profilingData_.end()) {
        return it->second;
    }
    return ProfileData();
}

void Profiler::printReport() const {
    if (profilingData_.empty()) {
        return;
    }
    
    std::cout << "\n=== CPU Profiling Report ===\n\n";
    std::cout << std::setw(20) << std::left << "Function"
              << std::setw(15) << std::right << "Calls"
              << std::setw(20) << std::right << "Total Time (μs)"
              << std::setw(20) << std::right << "Avg Time (μs)"
              << "\n";
    std::cout << std::string(75, '-') << "\n";
    
    // Sort by total time
    std::vector<ProfileData> data;
    for (const auto& [name, profile] : profilingData_) {
        data.push_back(profile);
    }
    
    std::sort(data.begin(), data.end(),
        [](const ProfileData& a, const ProfileData& b) {
            return a.duration > b.duration;
        });
    
    for (const auto& profile : data) {
        long long avgTime = profile.callCount > 0 
            ? profile.duration / profile.callCount 
            : 0;
        
        std::cout << std::setw(20) << std::left << profile.name
                  << std::setw(15) << std::right << profile.callCount
                  << std::setw(20) << std::right << profile.duration
                  << std::setw(20) << std::right << avgTime
                  << "\n";
    }
    
    std::cout << "\n";
}




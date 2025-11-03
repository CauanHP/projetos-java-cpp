#pragma once

#include <chrono>
#include <string>
#include <unordered_map>
#include <vector>

using Clock = std::chrono::high_resolution_clock;
using TimePoint = std::chrono::time_point<Clock>;

struct ProfileData {
    std::string name;
    long long duration;
    int callCount;
    
    ProfileData() : duration(0), callCount(0) {}
};

class Profiler {
public:
    Profiler();
    ~Profiler();
    
    void start(const std::string& name);
    void stop(const std::string& name);
    
    ProfileData getData(const std::string& name) const;
    void printReport() const;
    
private:
    std::unordered_map<std::string, TimePoint> activeSessions_;
    std::unordered_map<std::string, ProfileData> profilingData_;
};

class AutoProfiler {
public:
    AutoProfiler(Profiler& profiler, const std::string& name)
        : profiler_(profiler), name_(name) {
        profiler_.start(name_);
    }
    
    ~AutoProfiler() {
        profiler_.stop(name_);
    }

private:
    Profiler& profiler_;
    std::string name_;
};




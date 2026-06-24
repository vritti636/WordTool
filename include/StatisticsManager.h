#ifndef STATISTICS_MANAGER_H
#define STATISTICS_MANAGER_H

#include <chrono>
#include <string>
#include <vector>
#include "Trie.h"
#include "WordLadderSolver.h"

class ExecutionTimer {
public:
    ExecutionTimer();
    void reset();
    double elapsedMilliseconds() const;
    double elapsedMicroseconds() const;

private:
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
};

struct BenchmarkReport {
    std::string testName;
    double durationMs;
    size_t operationsCount;
    double opsPerSecond;
    std::string notes;
};

class StatisticsManager {
public:
    StatisticsManager() = default;
    ~StatisticsManager() = default;

    // Benchmarks lookup speed of Trie for standard hits/misses
    BenchmarkReport benchmarkTrieLookups(const Trie& trie, const std::vector<std::string>& sampleWords, size_t iterations = 100000);

    // Benchmarks word ladders and returns comparison text
    std::string benchmarkWordLadders(const WordLadderSolver& solver, const std::string& start, const std::string& target, 
                                     const std::unordered_set<std::string>& dict) const;

    // Formats system-wide memory report (Trie size, settings sizes)
    std::string getMemoryReport(const Trie& trie) const;
    
    // Exports benchmark results to a file
    bool exportReportToFile(const std::string& filepath, const std::string& reportContent) const;
};

#endif // STATISTICS_MANAGER_H

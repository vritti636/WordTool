#include "StatisticsManager.h"
#include "Logger.h"
#include <sstream>
#include <fstream>
#include <iomanip>

ExecutionTimer::ExecutionTimer() {
    reset();
}

void ExecutionTimer::reset() {
    m_start = std::chrono::high_resolution_clock::now();
}

double ExecutionTimer::elapsedMilliseconds() const {
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - m_start).count();
}

double ExecutionTimer::elapsedMicroseconds() const {
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::micro>(end - m_start).count();
}

BenchmarkReport StatisticsManager::benchmarkTrieLookups(const Trie& trie, const std::vector<std::string>& sampleWords, size_t iterations) {
    Logger::getInstance().info("StatisticsManager", "Running Trie lookup benchmark (" + std::to_string(iterations) + " iterations)...");
    
    if (sampleWords.empty()) {
        return {"Trie Lookup", 0.0, 0, 0.0, "No sample words provided"};
    }

    ExecutionTimer timer;
    size_t foundCount = 0;
    
    for (size_t i = 0; i < iterations; ++i) {
        const std::string& word = sampleWords[i % sampleWords.size()];
        if (trie.contains(word)) {
            foundCount++;
        }
    }

    double elapsedMs = timer.elapsedMilliseconds();
    double opsPerSec = (elapsedMs > 0.0) ? (static_cast<double>(iterations) / (elapsedMs / 1000.0)) : 0.0;

    BenchmarkReport report;
    report.testName = "Trie Lookup Speed";
    report.durationMs = elapsedMs;
    report.operationsCount = iterations;
    report.opsPerSecond = opsPerSec;
    report.notes = "Sample size: " + std::to_string(sampleWords.size()) + " words. Hits found: " + std::to_string(foundCount);

    Logger::getInstance().info("StatisticsManager", "Trie lookup speed: " + std::to_string(opsPerSec) + " ops/sec");
    return report;
}

std::string StatisticsManager::benchmarkWordLadders(const WordLadderSolver& solver, const std::string& start, const std::string& target, 
                                                     const std::unordered_set<std::string>& dict) const {
    Logger::getInstance().info("StatisticsManager", "Running Word Ladder benchmarks (" + start + " -> " + target + ")...");
    
    WordLadderResult resBFS = solver.solveBFS(start, target, dict);
    WordLadderResult resBiBFS = solver.solveBiBFS(start, target, dict);
    WordLadderResult resAStar = solver.solveAStar(start, target, dict);

    std::stringstream ss;
    ss << std::fixed << std::setprecision(4);
    ss << "====================================================================\n";
    ss << "                    WORD LADDER ALGORITHM COMPARISON                \n";
    ss << "            Start: " << start << " -> Target: " << target << "\n";
    ss << "====================================================================\n";
    ss << "| Algorithm         | Path Length | Explored Nodes | Execution Time |\n";
    ss << "|-------------------|-------------|----------------|----------------|\n";
    
    auto formatRow = [&](const WordLadderResult& r) {
        std::string pathLenStr = (r.path.empty()) ? "No Path" : std::to_string(r.path.size());
        ss << "| " << std::left << std::setw(17) << r.algorithmName
           << " | " << std::right << std::setw(11) << pathLenStr
           << " | " << std::right << std::setw(14) << r.exploredNodes
           << " | " << std::right << std::setw(10) << r.durationMs << " ms |\n";
    };

    formatRow(resBFS);
    formatRow(resBiBFS);
    formatRow(resAStar);
    ss << "====================================================================\n";
    
    if (!resBiBFS.path.empty()) {
        ss << "Path Found (Bi-BFS):\n  ";
        for (size_t i = 0; i < resBiBFS.path.size(); ++i) {
            ss << resBiBFS.path[i];
            if (i < resBiBFS.path.size() - 1) ss << " -> ";
        }
        ss << "\n";
    } else {
        ss << "No transformation path could be found in the current dictionary.\n";
    }

    std::string report = ss.str();
    Logger::getInstance().info("StatisticsManager", "Ladder benchmark finished.");
    return report;
}

std::string StatisticsManager::getMemoryReport(const Trie& trie) const {
    size_t nodeCount = trie.getNodeCount();
    size_t memBytes = trie.getEstimatedMemoryUsage();
    double memKb = static_cast<double>(memBytes) / 1024.0;
    double memMb = memKb / 1024.0;

    std::stringstream ss;
    ss << std::fixed << std::setprecision(2);
    ss << "==================================================\n";
    ss << "               MEMORY FOOTPRINT REPORT            \n";
    ss << "==================================================\n";
    ss << " Trie Allocated Nodes     : " << nodeCount << " nodes\n";
    ss << " Size per Trie Node       : " << sizeof(Trie::Node) << " bytes\n";
    ss << " Estimated Trie Heap Size : " << memKb << " KB (" << memMb << " MB)\n";
    ss << "==================================================\n";
    return ss.str();
}

bool StatisticsManager::exportReportToFile(const std::string& filepath, const std::string& reportContent) const {
    std::ofstream file(filepath, std::ios::out | std::ios::app);
    if (!file.is_open()) {
        Logger::getInstance().error("StatisticsManager", "Failed to export report to " + filepath);
        return false;
    }

    file << "\n--- REPORT GENERATED ---\n" << reportContent << "\n";
    file.close();
    Logger::getInstance().info("StatisticsManager", "Report successfully exported to " + filepath);
    return true;
}

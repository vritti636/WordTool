#ifndef WORD_LADDER_SOLVER_H
#define WORD_LADDER_SOLVER_H

#include <string>
#include <vector>
#include <unordered_set>
#include <chrono>

struct WordLadderResult {
    std::vector<std::string> path;
    size_t exploredNodes = 0;
    double durationMs = 0.0; // execution duration in milliseconds
    std::string algorithmName;
};

class WordLadderSolver {
public:
    WordLadderSolver() = default;
    ~WordLadderSolver() = default;

    // BFS Search
    WordLadderResult solveBFS(const std::string& start, const std::string& target, 
                              const std::unordered_set<std::string>& dict) const;

    // Bidirectional BFS Search
    WordLadderResult solveBiBFS(const std::string& start, const std::string& target, 
                                const std::unordered_set<std::string>& dict) const;

    // A* Search
    WordLadderResult solveAStar(const std::string& start, const std::string& target, 
                                const std::unordered_set<std::string>& dict) const;

private:
    // Helper to calculate heuristic: count mismatching characters
    int calculateHeuristic(const std::string& current, const std::string& target) const;
};

#endif // WORD_LADDER_SOLVER_H

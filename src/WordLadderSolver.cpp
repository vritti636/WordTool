#include "WordLadderSolver.h"
#include "Trie.h"
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <cmath>

int WordLadderSolver::calculateHeuristic(const std::string& current, const std::string& target) const {
    int mismatches = 0;
    size_t len = std::min(current.size(), target.size());
    for (size_t i = 0; i < len; ++i) {
        if (current[i] != target[i]) {
            mismatches++;
        }
    }
    return mismatches + std::abs(static_cast<int>(current.size()) - static_cast<int>(target.size()));
}

WordLadderResult WordLadderSolver::solveBFS(const std::string& start_raw, const std::string& target_raw, 
                                          const std::unordered_set<std::string>& dict) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    WordLadderResult result;
    result.algorithmName = "Standard BFS";

    std::string start = Trie::normalize(start_raw);
    std::string target = Trie::normalize(target_raw);

    if (start.empty() || target.empty() || start.size() != target.size()) {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    if (start == target) {
        result.path = {start};
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    std::queue<std::string> q;
    q.push(start);

    std::unordered_map<std::string, std::string> parent;
    parent[start] = "";

    std::unordered_set<std::string> visited;
    visited.insert(start);

    bool found = false;
    size_t exploredCount = 0;

    while (!q.empty()) {
        std::string curr = q.front();
        q.pop();
        exploredCount++;

        if (curr == target) {
            found = true;
            break;
        }

        std::string temp = curr;
        for (size_t i = 0; i < temp.size(); ++i) {
            char originalChar = temp[i];
            for (char c = 'a'; c <= 'z'; ++c) {
                if (c == originalChar) continue;
                temp[i] = c;

                if (dict.count(temp) && visited.find(temp) == visited.end()) {
                    visited.insert(temp);
                    parent[temp] = curr;
                    q.push(temp);
                }
            }
            temp[i] = originalChar;
        }
    }

    if (found) {
        std::string curr = target;
        while (!curr.empty()) {
            result.path.push_back(curr);
            curr = parent[curr];
        }
        std::reverse(result.path.begin(), result.path.end());
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    result.exploredNodes = exploredCount;
    return result;
}

WordLadderResult WordLadderSolver::solveBiBFS(const std::string& start_raw, const std::string& target_raw, 
                                            const std::unordered_set<std::string>& dict) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    WordLadderResult result;
    result.algorithmName = "Bidirectional BFS";

    std::string start = Trie::normalize(start_raw);
    std::string target = Trie::normalize(target_raw);

    if (start.empty() || target.empty() || start.size() != target.size()) {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    if (start == target) {
        result.path = {start};
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    std::queue<std::string> qStart, qEnd;
    qStart.push(start);
    qEnd.push(target);

    std::unordered_map<std::string, std::string> parentStart, parentEnd;
    parentStart[start] = "";
    parentEnd[target] = "";

    std::string intersectionWord = "";
    size_t exploredCount = 0;
    bool found = false;

    while (!qStart.empty() && !qEnd.empty()) {
        if (qStart.size() <= qEnd.size()) {
            std::string curr = qStart.front();
            qStart.pop();
            exploredCount++;

            std::string temp = curr;
            for (size_t i = 0; i < temp.size(); ++i) {
                char originalChar = temp[i];
                for (char c = 'a'; c <= 'z'; ++c) {
                    if (c == originalChar) continue;
                    temp[i] = c;

                    if (dict.count(temp)) {
                        if (parentEnd.find(temp) != parentEnd.end()) {
                            intersectionWord = temp;
                            parentStart[temp] = curr;
                            found = true;
                            break;
                        }
                        if (parentStart.find(temp) == parentStart.end()) {
                            parentStart[temp] = curr;
                            qStart.push(temp);
                        }
                    }
                }
                if (found) break;
                temp[i] = originalChar;
            }
        } else {
            std::string curr = qEnd.front();
            qEnd.pop();
            exploredCount++;

            std::string temp = curr;
            for (size_t i = 0; i < temp.size(); ++i) {
                char originalChar = temp[i];
                for (char c = 'a'; c <= 'z'; ++c) {
                    if (c == originalChar) continue;
                    temp[i] = c;

                    if (dict.count(temp)) {
                        if (parentStart.find(temp) != parentStart.end()) {
                            intersectionWord = temp;
                            parentEnd[temp] = curr;
                            found = true;
                            break;
                        }
                        if (parentEnd.find(temp) == parentEnd.end()) {
                            parentEnd[temp] = curr;
                            qEnd.push(temp);
                        }
                    }
                }
                if (found) break;
                temp[i] = originalChar;
            }
        }
        if (found) break;
    }

    if (found && !intersectionWord.empty()) {
        std::vector<std::string> pathStart;
        std::string curr = intersectionWord;
        while (!curr.empty()) {
            pathStart.push_back(curr);
            curr = parentStart[curr];
        }
        std::reverse(pathStart.begin(), pathStart.end());

        curr = parentEnd[intersectionWord];
        while (!curr.empty()) {
            pathStart.push_back(curr);
            curr = parentEnd[curr];
        }
        result.path = pathStart;
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    result.exploredNodes = exploredCount;
    return result;
}

WordLadderResult WordLadderSolver::solveAStar(const std::string& start_raw, const std::string& target_raw, 
                                            const std::unordered_set<std::string>& dict) const {
    auto startTime = std::chrono::high_resolution_clock::now();
    WordLadderResult result;
    result.algorithmName = "A* Search";

    std::string start = Trie::normalize(start_raw);
    std::string target = Trie::normalize(target_raw);

    if (start.empty() || target.empty() || start.size() != target.size()) {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    if (start == target) {
        result.path = {start};
        auto endTime = std::chrono::high_resolution_clock::now();
        result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    typedef std::pair<int, std::string> Element;
    std::priority_queue<Element, std::vector<Element>, std::greater<Element>> pq;
    
    std::unordered_map<std::string, int> gScore;
    std::unordered_map<std::string, std::string> parent;
    
    gScore[start] = 0;
    pq.push({calculateHeuristic(start, target), start});
    parent[start] = "";

    bool found = false;
    size_t exploredCount = 0;

    while (!pq.empty()) {
        Element topVal = pq.top();
        pq.pop();
        exploredCount++;

        std::string curr = topVal.second;

        if (curr == target) {
            found = true;
            break;
        }

        int currG = gScore[curr];
        
        std::string temp = curr;
        for (size_t i = 0; i < temp.size(); ++i) {
            char originalChar = temp[i];
            for (char c = 'a'; c <= 'z'; ++c) {
                if (c == originalChar) continue;
                temp[i] = c;

                if (dict.count(temp)) {
                    int tentativeG = currG + 1;
                    if (gScore.find(temp) == gScore.end() || tentativeG < gScore[temp]) {
                        gScore[temp] = tentativeG;
                        parent[temp] = curr;
                        int f = tentativeG + calculateHeuristic(temp, target);
                        pq.push({f, temp});
                    }
                }
            }
            temp[i] = originalChar;
        }
    }

    if (found) {
        std::string curr = target;
        while (!curr.empty()) {
            result.path.push_back(curr);
            curr = parent[curr];
        }
        std::reverse(result.path.begin(), result.path.end());
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    result.durationMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    result.exploredNodes = exploredCount;
    return result;
}

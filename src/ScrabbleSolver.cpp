#include "ScrabbleSolver.h"
#include <algorithm>
#include <array>
#include <functional>
#include <unordered_map>

const int ScrabbleSolver::LETTER_VALUES[26] = {
    1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10
};

int ScrabbleSolver::calculateBaseScore(const std::string& word) {
    int score = 0;
    for (char c : word) {
        if (std::isalpha(static_cast<unsigned char>(c))) {
            char lower = std::tolower(static_cast<unsigned char>(c));
            score += LETTER_VALUES[lower - 'a'];
        }
    }
    return score;
}

std::vector<ScrabbleWordResult> ScrabbleSolver::findBestWords(const Trie& trie, const std::string& tiles, int maxResults) const {
    std::array<int, 26> tileFreq;
    tileFreq.fill(0);
    int blankCount = 0;

    for (char c : tiles) {
        if (c == '?') {
            blankCount++;
        } else if (std::isalpha(static_cast<unsigned char>(c))) {
            char lower = std::tolower(static_cast<unsigned char>(c));
            tileFreq[lower - 'a']++;
        }
    }

    std::vector<ScrabbleWordResult> rawResults;
    std::string currentWord = "";

    // DFS search on Trie
    std::function<void(int, int)> dfs = [&](int nodeIdx, int currentScore) {
        if (nodeIdx == -1) return;
        
        if (trie.m_nodes[nodeIdx].terminal && !currentWord.empty()) {
            rawResults.push_back({currentWord, currentScore});
        }

        for (int i = 0; i < 26; ++i) {
            int nxt = trie.m_nodes[nodeIdx].nxt[i];
            if (nxt == -1) continue;

            char nextChar = static_cast<char>('a' + i);
            if (tileFreq[i] > 0) {
                tileFreq[i]--;
                currentWord.push_back(nextChar);
                dfs(nxt, currentScore + LETTER_VALUES[i]);
                currentWord.pop_back();
                tileFreq[i]++;
            } else if (blankCount > 0) {
                blankCount--;
                currentWord.push_back(nextChar);
                dfs(nxt, currentScore); // Blank tile gets 0 score
                currentWord.pop_back();
                blankCount++;
            }
        }
    };

    dfs(0, 0);

    // Keep the highest score for each unique word spelling
    std::unordered_map<std::string, int> bestScores;
    for (const auto& res : rawResults) {
        auto it = bestScores.find(res.word);
        if (it == bestScores.end() || res.score > it->second) {
            bestScores[res.word] = res.score;
        }
    }

    std::vector<ScrabbleWordResult> deduplicated;
    deduplicated.reserve(bestScores.size());
    for (const auto& pair : bestScores) {
        deduplicated.push_back({pair.first, pair.second});
    }

    // Sort by score (descending), then alphabetically
    std::sort(deduplicated.begin(), deduplicated.end(), [](const ScrabbleWordResult& a, const ScrabbleWordResult& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.word < b.word;
    });

    if (static_cast<int>(deduplicated.size()) > maxResults) {
        deduplicated.resize(maxResults);
    }

    return deduplicated;
}

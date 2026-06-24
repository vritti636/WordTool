#include "Trie.h"
#include <algorithm>
#include <queue>
#include <functional>

Trie::Trie() {
    m_nodes.emplace_back();    // root node for forward trie (index 0)
    m_revNodes.emplace_back(); // root node for reverse trie (index 0)
}

std::string Trie::normalize(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char ch : s) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        }
    }
    return out;
}

void Trie::insert(const std::string& raw) {
    std::string s = normalize(raw);
    if (s.empty()) return;

    // Insert into forward trie
    int cur = 0;
    for (char ch : s) {
        int idx = ch - 'a';
        if (m_nodes[cur].nxt[idx] == -1) {
            m_nodes[cur].nxt[idx] = static_cast<int>(m_nodes.size());
            m_nodes.emplace_back();
        }
        cur = m_nodes[cur].nxt[idx];
    }
    m_nodes[cur].terminal = true;

    // Insert into reversed trie
    insertReversed(s);
}

void Trie::insertReversed(const std::string& s) {
    int cur = 0;
    for (auto it = s.rbegin(); it != s.rend(); ++it) {
        int idx = *it - 'a';
        if (m_revNodes[cur].nxt[idx] == -1) {
            m_revNodes[cur].nxt[idx] = static_cast<int>(m_revNodes.size());
            m_revNodes.emplace_back();
        }
        cur = m_revNodes[cur].nxt[idx];
    }
    m_revNodes[cur].terminal = true;
}

bool Trie::contains(const std::string& raw) const {
    std::string s = normalize(raw);
    if (s.empty()) return false;
    int cur = 0;
    for (char ch : s) {
        int idx = ch - 'a';
        if (idx < 0 || idx > 25) return false;
        cur = m_nodes[cur].nxt[idx];
        if (cur == -1) return false;
    }
    return m_nodes[cur].terminal;
}

void Trie::collectAllWords(int nodeIdx, const std::string& currentPrefix, std::vector<std::string>& out) const {
    if (nodeIdx == -1) return;
    if (m_nodes[nodeIdx].terminal) {
        out.push_back(currentPrefix);
    }
    for (int i = 0; i < 26; ++i) {
        int nxtNode = m_nodes[nodeIdx].nxt[i];
        if (nxtNode != -1) {
            collectAllWords(nxtNode, currentPrefix + static_cast<char>('a' + i), out);
        }
    }
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix, int maxResults) const {
    std::string s = normalize(prefix);
    std::vector<std::string> results;
    int cur = 0;
    for (char ch : s) {
        int idx = ch - 'a';
        if (idx < 0 || idx > 25) return {};
        cur = m_nodes[cur].nxt[idx];
        if (cur == -1) return {};
    }

    collectAllWords(cur, s, results);
    
    // Sort results by length, then alphabetically (nice autocomplete heuristic)
    std::sort(results.begin(), results.end(), [](const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    });

    if (static_cast<int>(results.size()) > maxResults) {
        results.resize(maxResults);
    }
    return results;
}

std::vector<std::string> Trie::suffixSearch(const std::string& suffix, int maxResults) const {
    std::string s = normalize(suffix);
    if (s.empty()) return {};
    
    // Reverse suffix to query the reverse trie
    std::string revSuffix = s;
    std::reverse(revSuffix.begin(), revSuffix.end());

    int cur = 0;
    for (char ch : revSuffix) {
        int idx = ch - 'a';
        if (idx < 0 || idx > 25) return {};
        cur = m_revNodes[cur].nxt[idx];
        if (cur == -1) return {};
    }

    // Collect matching reversed words using the reverse trie structure
    std::vector<std::string> revResults;
    
    // Custom helper for reverse trie collection
    std::function<void(int, const std::string&)> collectRev = [&](int node, const std::string& prefix) {
        if (node == -1) return;
        if (m_revNodes[node].terminal) {
            std::string original = prefix;
            std::reverse(original.begin(), original.end());
            revResults.push_back(original);
        }
        for (int i = 0; i < 26; ++i) {
            int nxtNode = m_revNodes[node].nxt[i];
            if (nxtNode != -1) {
                collectRev(nxtNode, prefix + static_cast<char>('a' + i));
            }
        }
    };

    collectRev(cur, revSuffix);

    // Sort by length and alphabetical
    std::sort(revResults.begin(), revResults.end(), [](const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return a.size() < b.size();
        return a < b;
    });

    if (static_cast<int>(revResults.size()) > maxResults) {
        revResults.resize(maxResults);
    }
    return revResults;
}

std::vector<std::string> Trie::fuzzySearch(const std::string& query, int maxDistance, int maxResults) const {
    std::string s = normalize(query);
    if (s.empty()) return {};

    std::vector<std::pair<std::string, int>> matches; // pair: word, distance
    std::vector<int> currentRow(s.size() + 1);
    for (size_t i = 0; i <= s.size(); ++i) {
        currentRow[i] = static_cast<int>(i);
    }

    std::string currentWord = "";
    fuzzyDfs(0, s, currentRow, currentWord, maxDistance, matches);

    // Sort by distance (closest first), then by length, then alphabetically
    std::sort(matches.begin(), matches.end(), [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
        if (a.second != b.second) return a.second < b.second;
        if (a.first.size() != b.first.size()) return a.first.size() < b.first.size();
        return a.first < b.first;
    });

    std::vector<std::string> results;
    results.reserve(std::min(static_cast<int>(matches.size()), maxResults));
    for (int i = 0; i < std::min(static_cast<int>(matches.size()), maxResults); ++i) {
        results.push_back(matches[i].first);
    }
    return results;
}

void Trie::fuzzyDfs(int nodeIdx, const std::string& query, std::vector<int>& currentTableRow, 
                     std::string& currentWord, int maxDistance, std::vector<std::pair<std::string, int>>& results) const {
    if (nodeIdx == -1) return;

    int cols = static_cast<int>(query.size());
    if (m_nodes[nodeIdx].terminal) {
        int dist = currentTableRow[cols];
        if (dist <= maxDistance) {
            results.emplace_back(currentWord, dist);
        }
    }

    std::vector<int> nextRow(cols + 1);
    for (int i = 0; i < 26; ++i) {
        int nxtNode = m_nodes[nodeIdx].nxt[i];
        if (nxtNode == -1) continue;

        char c = static_cast<char>('a' + i);
        nextRow[0] = currentTableRow[0] + 1;

        int minElement = nextRow[0];
        for (int j = 1; j <= cols; ++j) {
            int insertCost = nextRow[j - 1] + 1;
            int deleteCost = currentTableRow[j] + 1;
            int substituteCost = currentTableRow[j - 1] + ((query[j - 1] == c) ? 0 : 1);

            nextRow[j] = std::min({insertCost, deleteCost, substituteCost});
            minElement = std::min(minElement, nextRow[j]);
        }

        // Prune the branch if the minimum edit distance in this row exceeds maxDistance
        if (minElement <= maxDistance) {
            currentWord.push_back(c);
            fuzzyDfs(nxtNode, query, nextRow, currentWord, maxDistance, results);
            currentWord.pop_back();
        }
    }
}

std::vector<std::string> Trie::collectWildcard(const std::string& pattern) const {
    std::string pat = normalize(pattern);
    // Note: normalize strips '?' if we use isalpha! Wait, we need '?' to persist.
    // Let's re-normalize manually to allow '?'
    std::string cleanPat;
    for (char ch : pattern) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
            cleanPat.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        } else if (ch == '?') {
            cleanPat.push_back('?');
        }
    }

    std::vector<std::string> out;
    std::string cur;
    
    std::function<void(int, int)> dfs = [&](int node, int pos) {
        if (node == -1) return;
        if (pos == static_cast<int>(cleanPat.size())) {
            if (m_nodes[node].terminal) out.push_back(cur);
            return;
        }
        char c = cleanPat[pos];
        if (c == '?') {
            for (int j = 0; j < 26; j++) {
                int nxt = m_nodes[node].nxt[j];
                if (nxt != -1) {
                    cur.push_back(static_cast<char>('a' + j));
                    dfs(nxt, pos + 1);
                    cur.pop_back();
                }
            }
        } else {
            int j = c - 'a';
            if (j < 0 || j > 25) return;
            int nxt = m_nodes[node].nxt[j];
            if (nxt != -1) {
                cur.push_back(c);
                dfs(nxt, pos + 1);
                cur.pop_back();
            }
        }
    };
    dfs(0, 0);
    return out;
}

size_t Trie::getNodeCount() const {
    return m_nodes.size() + m_revNodes.size();
}

size_t Trie::getEstimatedMemoryUsage() const {
    return getNodeCount() * sizeof(Node);
}

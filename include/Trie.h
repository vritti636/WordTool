#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <array>
#include <memory>

class Trie {
    friend class BoggleSolver;
    friend class ScrabbleSolver;
public:
    struct Node {
        std::array<int, 26> nxt;
        bool terminal;
        Node() {
            nxt.fill(-1);
            terminal = false;
        }
    };

    Trie();
    ~Trie() = default;

    // Normalizes strings: filters non-alpha, converts to lowercase
    static std::string normalize(const std::string& s);

    // Basic Operations
    void insert(const std::string& word);
    bool contains(const std::string& word) const;

    // Advanced Searches
    std::vector<std::string> autocomplete(const std::string& prefix, int maxResults = 10) const;
    std::vector<std::string> suffixSearch(const std::string& suffix, int maxResults = 10) const;
    std::vector<std::string> fuzzySearch(const std::string& query, int maxDistance, int maxResults = 10) const;
    std::vector<std::string> collectWildcard(const std::string& pattern) const;

    // Analytics
    size_t getNodeCount() const;
    size_t getEstimatedMemoryUsage() const;

private:
    std::vector<Node> m_nodes;
    std::vector<Node> m_revNodes; // Used for suffix search on reversed words

    void insertReversed(const std::string& word);
    void collectAllWords(int nodeIdx, const std::string& currentPrefix, std::vector<std::string>& out) const;
    
    // Levenshtein DFS helper
    void fuzzyDfs(int nodeIdx, const std::string& query, std::vector<int>& currentTableRow, 
                  std::string& currentWord, int maxDistance, std::vector<std::pair<std::string, int>>& results) const;
};

#endif // TRIE_H

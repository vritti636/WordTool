#ifndef DICTIONARY_MANAGER_H
#define DICTIONARY_MANAGER_H

#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include "Trie.h"

struct DictionaryStats {
    size_t totalWords = 0;
    double averageWordLength = 0.0;
    std::string longestWord;
    std::string shortestWord;
    std::unordered_map<char, size_t> letterFrequencies;
};

class DictionaryManager {
public:
    DictionaryManager();
    ~DictionaryManager() = default;

    // Loads dictionary from file into Trie and Set
    bool loadDictionary(const std::string& filepath, Trie& trie, std::unordered_set<std::string>& wordSet);

    // Generates a large dictionary (100,000+ words) and writes it to file
    bool generateDefaultDictionaryFile(const std::string& filepath, size_t targetSize = 100000);

    // Gets statistics of the currently loaded dictionary
    const DictionaryStats& getStats() const;

private:
    void calculateStats(const std::vector<std::string>& words);

    DictionaryStats m_stats;
};

#endif // DICTIONARY_MANAGER_H

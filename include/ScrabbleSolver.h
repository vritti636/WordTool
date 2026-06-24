#ifndef SCRABBLE_SOLVER_H
#define SCRABBLE_SOLVER_H

#include <string>
#include <vector>
#include "Trie.h"

struct ScrabbleWordResult {
    std::string word;
    int score;
};

class ScrabbleSolver {
public:
    ScrabbleSolver() = default;
    ~ScrabbleSolver() = default;

    // Calculates the base Scrabble score of a word (assuming no blank tiles)
    static int calculateBaseScore(const std::string& word);

    // Finds all words that can be made from a set of letters (supports '?' as blank tile)
    // Returns them sorted by score in descending order
    std::vector<ScrabbleWordResult> findBestWords(const Trie& trie, const std::string& tiles, int maxResults = 50) const;

private:
    static const int LETTER_VALUES[26];
};

#endif // SCRABBLE_SOLVER_H

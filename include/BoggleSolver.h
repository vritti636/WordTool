#ifndef BOGGLE_SOLVER_H
#define BOGGLE_SOLVER_H

#include <string>
#include <vector>
#include <set>
#include "Trie.h"

struct BoggleWordResult {
    std::string word;
    int score;
};

struct BoggleResults {
    std::vector<BoggleWordResult> words;
    int totalScore = 0;
    std::vector<std::string> longestWords;
};

class BoggleSolver {
public:
    BoggleSolver() = default;
    ~BoggleSolver() = default;

    // Generates a random boggle board of size RxC
    std::vector<std::string> generateBoard(int rows, int cols);

    // Solves the given boggle board using Trie-based DFS
    BoggleResults solve(const Trie& trie, const std::vector<std::string>& board, int minWordLen = 3);

    // Calculates the score of a word based on standard Boggle rules
    static int calculateWordScore(const std::string& word);

private:
    static const std::vector<std::string> DICE_4x4;
    static const std::vector<std::string> DICE_5x5;
};

#endif // BOGGLE_SOLVER_H

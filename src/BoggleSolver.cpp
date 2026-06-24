#include "BoggleSolver.h"
#include "Logger.h"
#include <random>
#include <algorithm>
#include <chrono>

const std::vector<std::string> BoggleSolver::DICE_4x4 = {
    "RIFOBX", "IFEHEY", "DENOWS", "UTOKND",
    "HMSRAO", "LUPETS", "ACITOA", "YLGKUE",
    "QBMJOA", "EHISPN", "VETIGN", "BALIYT",
    "EZAVND", "RALESC", "UWILRG", "PACEMD"
};

const std::vector<std::string> BoggleSolver::DICE_5x5 = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCENST",
    "CEIILT", "CEILPT", "CEIPST", "DDHNOT", "DHHLOR",
    "DHLNOR", "DHLNRS", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};

std::vector<std::string> BoggleSolver::generateBoard(int rows, int cols) {
    std::vector<std::string> board(rows, std::string(cols, ' '));
    
    unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());
    std::mt19937 rng(seed);

    if (rows == 4 && cols == 4) {
        std::vector<std::string> dice = DICE_4x4;
        std::shuffle(dice.begin(), dice.end(), rng);
        int idx = 0;
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                std::uniform_int_distribution<int> roll(0, 5);
                char letter = dice[idx++][roll(rng)];
                board[r][c] = std::tolower(static_cast<unsigned char>(letter));
            }
        }
    } else if (rows == 5 && cols == 5) {
        std::vector<std::string> dice = DICE_5x5;
        std::shuffle(dice.begin(), dice.end(), rng);
        int idx = 0;
        for (int r = 0; r < 5; ++r) {
            for (int c = 0; c < 5; ++c) {
                std::uniform_int_distribution<int> roll(0, 5);
                char letter = dice[idx++][roll(rng)];
                board[r][c] = std::tolower(static_cast<unsigned char>(letter));
            }
        }
    } else {
        // Fallback for custom or larger sizes (e.g. 6x6): Use English letter frequencies
        // Approx letter frequencies in English: E:12%, T:9%, A:8%, O:8%, I:7%, N:7%, S:6%, H:6%, R:6%, D:4%, L:4%, C:3%, U:3%, M:3%, W:2%, F:2%, G:2%, Y:2%, P:2%, B:1.5%, V:1%, K:0.8%, J:0.15%, X:0.15%, Q:0.1%, Z:0.07%
        std::string freqPool = 
            "eeeeeeeeeeeeeeeeeeeeeeee"
            "tttttttttttttttttt"
            "aaaaaaaaaaaaaaaa"
            "oooooooooooooooo"
            "iiiiiiiiiiiiii"
            "nnnnnnnnnnnnnn"
            "ssssssssssss"
            "hhhhhhhhhhhh"
            "rrrrrrrrrrrr"
            "dddddddd"
            "llllllll"
            "cccccc"
            "uuuuuu"
            "mmmmmm"
            "wwww"
            "ffff"
            "gggg"
            "yyyy"
            "pppp"
            "bbb"
            "vv"
            "kk"
            "j"
            "x"
            "q"
            "z";
        
        std::uniform_int_distribution<size_t> dist(0, freqPool.size() - 1);
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                board[r][c] = freqPool[dist(rng)];
            }
        }
    }
    
    return board;
}

int BoggleSolver::calculateWordScore(const std::string& word) {
    size_t len = word.size();
    if (len < 3) return 0;
    if (len == 3 || len == 4) return 1;
    if (len == 5) return 2;
    if (len == 6) return 3;
    if (len == 7) return 5;
    return 11; // 8 or more letters
}

BoggleResults BoggleSolver::solve(const Trie& trie, const std::vector<std::string>& board, int minWordLen) {
    BoggleResults results;
    int R = static_cast<int>(board.size());
    if (R == 0) return results;
    int C = static_cast<int>(board[0].size());

    // Normalize board letters to lowercase
    std::vector<std::string> cleanBoard = board;
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            cleanBoard[r][c] = std::tolower(static_cast<unsigned char>(board[r][c]));
        }
    }

    std::set<std::string> foundWords;
    std::vector<std::vector<bool>> visited(R, std::vector<bool>(C, false));
    std::string currentStr = "";

    // 8-directional offsets
    const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    std::function<void(int, int, int)> dfs = [&](int nodeIdx, int r, int c) {
        if (r < 0 || r >= R || c < 0 || c >= C || visited[r][c]) return;

        char letter = cleanBoard[r][c];
        int idx = letter - 'a';
        if (idx < 0 || idx > 25) return;

        int nxtNode = trie.m_nodes[nodeIdx].nxt[idx];
        if (nxtNode == -1) return;

        visited[r][c] = true;
        currentStr.push_back(letter);

        if (trie.m_nodes[nxtNode].terminal && static_cast<int>(currentStr.size()) >= minWordLen) {
            foundWords.insert(currentStr);
        }

        for (int k = 0; k < 8; ++k) {
            dfs(nxtNode, r + dr[k], c + dc[k]);
        }

        currentStr.pop_back();
        visited[r][c] = false;
    };

    // Run DFS starting from each cell on the board
    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
            dfs(0, r, c);
        }
    }

    // Populate results
    results.words.reserve(foundWords.size());
    size_t longestWordLen = 0;

    for (const auto& w : foundWords) {
        int score = calculateWordScore(w);
        results.words.push_back({w, score});
        results.totalScore += score;
        longestWordLen = std::max(longestWordLen, w.size());
    }

    // Find all words matching the longest word length
    if (longestWordLen >= 3) {
        for (const auto& w : foundWords) {
            if (w.size() == longestWordLen) {
                results.longestWords.push_back(w);
            }
        }
    }

    // Sort results: highest score first, then alphabetically
    std::sort(results.words.begin(), results.words.end(), [](const BoggleWordResult& a, const BoggleWordResult& b) {
        if (a.score != b.score) return a.score > b.score;
        return a.word < b.word;
    });

    Logger::getInstance().info("BoggleSolver", "Solved board. Found " + std::to_string(results.words.size()) + " words. Total score: " + std::to_string(results.totalScore));
    return results;
}

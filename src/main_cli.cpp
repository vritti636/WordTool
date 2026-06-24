#include "Trie.h"
#include "DictionaryManager.h"
#include "BoggleSolver.h"
#include "WordLadderSolver.h"
#include "ScrabbleSolver.h"
#include "GameManager.h"
#include "StatisticsManager.h"
#include "Config.h"
#include "Logger.h"
#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>
#include <chrono>
#include <algorithm>
#include <iomanip>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#else
#include <thread>
#include <unistd.h>
#endif

using namespace std;

void printHeader(const string& title) {
    cout << "\n==================================================\n";
    cout << "  " << title << "\n";
    cout << "==================================================\n";
}

void showMenu() {
    cout << "\n==================================================\n";
    cout << "              WORDTOOL ADVANCED SUITE              \n";
    cout << "==================================================\n";
    cout << " 1) Word Lookup & Autocomplete\n";
    cout << " 2) Suffix Search & Fuzzy Search\n";
    cout << " 3) Scrabble Assistant (Blank Tiles Support)\n";
    cout << " 4) Boggle Solver (Grid Generator + Scoring)\n";
    cout << " 5) Word Ladder (BFS vs Bi-BFS vs A* Performance)\n";
    cout << " 6) Game Mode: Word Scramble (Casual)\n";
    cout << " 7) Game Mode: Timed Challenge (60s)\n";
    cout << " 8) Game Mode: Local PvP Battle\n";
    cout << " 9) View Dictionary Statistics & Memory Footprint\n";
    cout << "10) View Achievements & High-Score Leaderboard\n";
    cout << "11) Run Performance Benchmarks\n";
    cout << "12) Quit\n";
    cout << "--------------------------------------------------\n";
    cout << "Enter Choice (1-12): " << flush;
}

int main() {
    #ifdef _WIN32
    system("color");
    #endif

    Logger::getInstance().setMinLevel(LogLevel::INFO);
    Logger::getInstance().info("CLI", "WordTool Starting Up...");

    Config& config = Config::getInstance();
    config.load("config.ini");
    string dictPath = config.getString("dictionary_path", "data/dictionary_large.txt");
    string histPath = config.getString("game_history_path", "data/game_history.txt");

    Trie trie;
    unordered_set<string> wordSet;
    DictionaryManager dictMgr;

    ifstream checkFile(dictPath);
    if (!checkFile.good()) {
        cout << "Dictionary file not found. Generating default 100,000+ word dictionary...\n";
        dictMgr.generateDefaultDictionaryFile(dictPath, 100000);
    } else {
        checkFile.close();
    }

    cout << "Loading dictionary into fast search indices. Please wait...\n";
    ExecutionTimer loadTimer;
    if (!dictMgr.loadDictionary(dictPath, trie, wordSet)) {
        cout << "CRITICAL ERROR: Failed to load dictionary from " << dictPath << "\n";
        return 1;
    }
    double loadTime = loadTimer.elapsedMilliseconds();
    cout << "Dictionary Loaded! Words: " << wordSet.size() << " (" << loadTime << " ms)\n";

    GameManager gameMgr;
    gameMgr.initializeLeaderboard(histPath);

    BoggleSolver boggleSolver;
    WordLadderSolver ladderSolver;
    ScrabbleSolver scrabbleSolver;
    StatisticsManager statsMgr;

    while (true) {
        showMenu();
        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid choice. Enter a number (1-12).\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            printHeader("WORD LOOKUP & AUTOCOMPLETE");
            cout << "Enter word/prefix to search: ";
            string query;
            cin >> query;
            
            bool found = trie.contains(query);
            cout << "Exact word matches: " << (found ? "\033[1;32mFOUND\033[0m" : "\033[1;31mNOT FOUND\033[0m") << "\n\n";
            
            auto completions = trie.autocomplete(query, 10);
            cout << "Prefix suggestions (Autocomplete):\n";
            if (completions.empty()) {
                cout << "  No suggestions found.\n";
            } else {
                for (const auto& w : completions) {
                    cout << "  - " << w << "\n";
                }
            }
        }
        else if (choice == 2) {
            printHeader("SUFFIX & FUZZY SEARCH");
            cout << "1) Suffix Search\n2) Fuzzy Search (Misspelling corrector)\nChoice (1-2): ";
            int mode;
            cin >> mode;
            if (mode == 1) {
                cout << "Enter suffix (e.g. \"ing\"): ";
                string suf;
                cin >> suf;
                auto results = trie.suffixSearch(suf, 10);
                cout << "Suffix matches:\n";
                for (const auto& w : results) cout << "  - " << w << "\n";
            } else if (mode == 2) {
                cout << "Enter search word: ";
                string query;
                cin >> query;
                cout << "Enter maximum edit distance (1-3): ";
                int dist;
                cin >> dist;
                auto results = trie.fuzzySearch(query, dist, 10);
                cout << "Fuzzy suggestions:\n";
                for (const auto& w : results) cout << "  - " << w << "\n";
            }
        }
        else if (choice == 3) {
            printHeader("SCRABBLE ASSISTANT");
            cout << "Enter your tiles (Use '?' for blank tiles): ";
            string tiles;
            cin >> tiles;
            
            auto results = scrabbleSolver.findBestWords(trie, tiles, 15);
            cout << "\nHighest Scoring Words From Letters:\n";
            if (results.empty()) {
                cout << "  No words can be formed.\n";
            } else {
                for (const auto& r : results) {
                    cout << "  - " << left << setw(15) << r.word << " (Score: " << r.score << ")\n";
                }
            }
        }
        else if (choice == 4) {
            printHeader("BOGGLE SOLVER");
            cout << "Enter board size (4 for 4x4, 5 for 5x5, 6 for 6x6): ";
            int size;
            cin >> size;
            if (size < 3 || size > 6) {
                cout << "Unsupported size. Resetting to 4x4.\n";
                size = 4;
            }
            
            auto board = boggleSolver.generateBoard(size, size);
            cout << "\nGenerated Random Board:\n";
            for (const auto& row : board) {
                cout << "  ";
                for (char ch : row) {
                    cout << (char)toupper(ch) << " ";
                }
                cout << "\n";
            }
            
            cout << "\nSolving...\n";
            auto bResults = boggleSolver.solve(trie, board, 3);
            cout << "Total Words Found: " << bResults.words.size() << "\n";
            cout << "Total Score      : " << bResults.totalScore << "\n";
            if (!bResults.longestWords.empty()) {
                cout << "Longest Word(s)  : ";
                for (const auto& w : bResults.longestWords) cout << w << " ";
                cout << "\n";
            }
            
            cout << "\nTop 15 Scoring Words:\n";
            int count = 0;
            for (const auto& wRes : bResults.words) {
                cout << "  " << left << setw(12) << wRes.word << " (" << wRes.score << " pts)\n";
                if (++count >= 15) break;
            }
        }
        else if (choice == 5) {
            printHeader("WORD LADDER PERFORMANCE BENCHMARK");
            cout << "Enter Start Word: ";
            string start;
            cin >> start;
            cout << "Enter Target Word: ";
            string target;
            cin >> target;
            
            if (start.size() != target.size()) {
                cout << "Error: Start and target word must be same length!\n";
                continue;
            }
            
            string report = statsMgr.benchmarkWordLadders(ladderSolver, start, target, wordSet);
            cout << "\n" << report << "\n";
            
            cout << "Do you want to save this benchmark report to benchmarks.txt? (y/n): ";
            char saveChoice;
            cin >> saveChoice;
            if (saveChoice == 'y' || saveChoice == 'Y') {
                statsMgr.exportReportToFile("benchmarks.txt", report);
            }
        }
        else if (choice == 6) {
            printHeader("WORD SCRAMBLE (CASUAL GAME)");
            cout << "Select Difficulty (1: Easy, 2: Medium, 3: Hard): ";
            int diffChoice;
            cin >> diffChoice;
            Difficulty diff = Difficulty::EASY;
            if (diffChoice == 2) diff = Difficulty::MEDIUM;
            else if (diffChoice == 3) diff = Difficulty::HARD;

            vector<string> dictList(wordSet.begin(), wordSet.end());
            string pick = gameMgr.getRandomWord(dictList, diff);
            string scrambled = gameMgr.scrambleWord(pick);

            cout << "\nScrambled Word: \033[1;36m" << scrambled << "\033[0m\n";
            cout << "Your Guess: ";
            string guess;
            cin >> guess;
            
            std::transform(guess.begin(), guess.end(), guess.begin(), ::tolower);

            if (guess == pick) {
                cout << "\033[1;32mCORRECT! Excellent job!\033[0m\n";
                gameMgr.unlockAchievement("first_win");
                if (diff == Difficulty::HARD) {
                    gameMgr.unlockAchievement("hard_solver");
                }
            } else {
                cout << "\033[1;31mINCORRECT!\033[0m The word was: " << pick << "\n";
            }
        }
        else if (choice == 7) {
            printHeader("TIMED CHALLENGE (60 SECONDS)");
            cout << "Type as many scrambled words as you can! Ready... Set... Go!\n";
            
            #ifdef _WIN32
            Sleep(1000);
            #else
            this_thread::sleep_for(chrono::seconds(1));
            #endif

            auto startChallenge = chrono::high_resolution_clock::now();
            vector<string> dictList(wordSet.begin(), wordSet.end());
            int score = 0;
            int rounds = 0;

            while (true) {
                auto now = chrono::high_resolution_clock::now();
                double elapsed = chrono::duration<double>(now - startChallenge).count();
                if (elapsed >= 60.0) {
                    break;
                }

                string pick = gameMgr.getRandomWord(dictList, Difficulty::EASY);
                string scrambled = gameMgr.scrambleWord(pick);
                
                cout << "\n[" << (60 - (int)elapsed) << "s remaining] Solve: \033[1;36m" << scrambled << "\033[0m\n";
                cout << "Answer (type 'skip' to pass): ";
                string guess;
                cin >> guess;
                
                std::transform(guess.begin(), guess.end(), guess.begin(), ::tolower);

                if (guess == "skip") {
                    continue;
                }
                
                if (guess == pick) {
                    score += 10;
                    cout << "Correct! (+10 pts)\n";
                } else {
                    cout << "Wrong! The word was: " << pick << "\n";
                }
                rounds++;
            }

            cout << "\n============================================\n";
            cout << "       TIME'S UP! GAME OVER                 \n";
            cout << "  Your Final Score: \033[1;32m" << score << " points\033[0m\n";
            cout << "============================================\n";

            cout << "Enter your name for the leaderboard: ";
            string name;
            cin >> name;
            gameMgr.addLeaderboardEntry(name, score, "Timed Challenge");
        }
        else if (choice == 8) {
            printHeader("LOCAL PVP WORD BATTLE");
            cout << "Player 1 Name: ";
            string p1Name;
            cin >> p1Name;
            cout << "Player 2 Name: ";
            string p2Name;
            cin >> p2Name;

            vector<string> dictList(wordSet.begin(), wordSet.end());
            int p1Score = 0;
            int p2Score = 0;

            for (int r = 1; r <= 3; ++r) {
                cout << "\n--- ROUND " << r << " ---\n";
                
                string pick1 = gameMgr.getRandomWord(dictList, Difficulty::MEDIUM);
                string scrambled1 = gameMgr.scrambleWord(pick1);
                cout << p1Name << "'s Turn! Solve: \033[1;36m" << scrambled1 << "\033[0m\nGuess: ";
                string guess1;
                cin >> guess1;
                std::transform(guess1.begin(), guess1.end(), guess1.begin(), ::tolower);
                if (guess1 == pick1) {
                    p1Score += 10;
                    cout << "Correct!\n";
                } else {
                    cout << "Incorrect! Word was " << pick1 << "\n";
                }

                string pick2 = gameMgr.getRandomWord(dictList, Difficulty::MEDIUM);
                string scrambled2 = gameMgr.scrambleWord(pick2);
                cout << p2Name << "'s Turn! Solve: \033[1;36m" << scrambled2 << "\033[0m\nGuess: ";
                string guess2;
                cin >> guess2;
                std::transform(guess2.begin(), guess2.end(), guess2.begin(), ::tolower);
                if (guess2 == pick2) {
                    p2Score += 10;
                    cout << "Correct!\n";
                } else {
                    cout << "Incorrect! Word was " << pick2 << "\n";
                }
            }

            printHeader("BATTLE RESULTS");
            cout << p1Name << ": " << p1Score << " pts\n";
            cout << p2Name << ": " << p2Score << " pts\n";
            
            if (p1Score > p2Score) {
                cout << "\033[1;32m" << p1Name << " WINS THE BATTLE!\033[0m\n";
            } else if (p2Score > p1Score) {
                cout << "\033[1;32m" << p2Name << " WINS THE BATTLE!\033[0m\n";
            } else {
                cout << "IT'S A DRAW!\n";
            }

            gameMgr.unlockAchievement("pvp_gladiator");
        }
        else if (choice == 9) {
            printHeader("DICTIONARY STATS & SYSTEM ANALYTICS");
            const auto& stats = dictMgr.getStats();
            cout << "Loaded Words         : " << stats.totalWords << "\n";
            cout << "Average Word Length  : " << stats.averageWordLength << "\n";
            cout << "Longest Word         : " << stats.longestWord << "\n";
            cout << "Shortest Word        : " << stats.shortestWord << "\n\n";

            string memRep = statsMgr.getMemoryReport(trie);
            cout << memRep << "\n";
        }
        else if (choice == 10) {
            printHeader("LEADERBOARDS & ACHIEVEMENTS");
            cout << "1) Leaderboards\n2) Achievements\nChoice (1-2): ";
            int viewChoice;
            cin >> viewChoice;
            if (viewChoice == 1) {
                auto top = gameMgr.getTopScores("Timed Challenge", 5);
                cout << "\n--- TIMED CHALLENGE LEADERS ---\n";
                int rank = 1;
                for (const auto& entry : top) {
                    cout << " #" << rank++ << " " << left << setw(15) << entry.playerName 
                         << " Score: " << right << setw(4) << entry.score 
                         << "  Date: " << entry.timestamp << "\n";
                }
            } else if (viewChoice == 2) {
                cout << "\n--- ACHIEVEMENTS ---\n";
                for (const auto& ach : gameMgr.getAchievements()) {
                    cout << (ach.unlocked ? " \033[1;32m[UNLOCKED]\033[0m " : " [ LOCKED ] ") 
                         << left << setw(20) << ach.title << " : " << ach.description << "\n";
                }
            }
        }
        else if (choice == 11) {
            printHeader("AUTOMATED BENCHMARKS");
            vector<string> listForBench = {"about", "above", "apple", "banana", "category", "education", "developer", "hyperactive", "microscope", "telecommunication"};
            auto bRep = statsMgr.benchmarkTrieLookups(trie, listForBench, 500000);
            cout << "Benchmark Test   : " << bRep.testName << "\n";
            cout << "Total Operations : " << bRep.operationsCount << "\n";
            cout << "Elapsed Time     : " << bRep.durationMs << " ms\n";
            cout << "Operations/sec   : " << bRep.opsPerSecond << " ops/sec\n";
            cout << "Notes            : " << bRep.notes << "\n";
        }
        else if (choice == 12) {
            cout << "Exiting. Goodbye!\n";
            break;
        }
    }

    return 0;
}

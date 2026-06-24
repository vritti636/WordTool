#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QTableWidget>
#include <QGridLayout>
#include <QTimer>
#include <unordered_set>

#include "Trie.h"
#include "BoggleSolver.h"
#include "WordLadderSolver.h"
#include "ScrabbleSolver.h"
#include "GameManager.h"
#include "StatisticsManager.h"
#include "DictionaryManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() = default;

private slots:
    void toggleTheme();
    
    // Trie Tab Slots
    void onTrieSearchTextChanged(const QString& text);
    void onTrieFuzzySearch();
    void onTrieSuffixSearch();

    // Boggle Tab Slots
    void onBoggleGenerate();
    void onBoggleSolve();
    void onBoggleGuessSubmit();
    void onBoggleTimerTick();

    // Word Ladder Tab Slots
    void onLadderCompare();

    // Scrabble Tab Slots
    void onScrabbleSolve();

    // Game Tab Slots
    void onGameStart();
    void onGameSubmit();
    void onGameTimerTick();

private:
    void initData();
    void createTabs();
    void applyTheme(bool darkMode);

    // Sub-tab creation helpers
    QWidget* createTrieTab();
    QWidget* createBoggleTab();
    QWidget* createLadderTab();
    QWidget* createScrabbleTab();
    QWidget* createGameTab();
    QWidget* createLeaderboardTab();

    // Theme state
    bool m_darkMode;

    // Core engines
    Trie m_trie;
    std::unordered_set<std::string> m_wordSet;
    DictionaryManager m_dictMgr;
    BoggleSolver m_boggleSolver;
    WordLadderSolver m_ladderSolver;
    ScrabbleSolver m_scrabbleSolver;
    GameManager m_gameMgr;
    StatisticsManager m_statsMgr;

    // GUI Elements - General
    QTabWidget* m_tabWidget;
    QPushButton* m_themeBtn;

    // GUI Elements - Trie Tab
    QLineEdit* m_trieInput;
    QListWidget* m_trieResultList;
    QLineEdit* m_trieSuffixInput;
    QLineEdit* m_trieFuzzyInput;
    QSpinBox* m_trieFuzzyDist;
    QLabel* m_trieStatusLabel;

    // GUI Elements - Boggle Tab
    QGridLayout* m_boggleGrid;
    std::vector<std::vector<QLabel*>> m_boggleLabels;
    std::vector<std::string> m_boggleBoard;
    QLineEdit* m_boggleInput;
    QLabel* m_boggleTimerLabel;
    QLabel* m_boggleScoreLabel;
    QListWidget* m_boggleSolvedList;
    QPushButton* m_boggleSolveBtn;
    QPushButton* m_boggleGenBtn;
    int m_boggleTimeRemaining;
    QTimer* m_boggleTimer;
    int m_boggleScore;
    std::unordered_set<std::string> m_boggleGuessedWords;

    // GUI Elements - Word Ladder Tab
    QLineEdit* m_ladderStartInput;
    QLineEdit* m_ladderTargetInput;
    QTableWidget* m_ladderTable;
    QListWidget* m_ladderPathList;

    // GUI Elements - Scrabble Tab
    QLineEdit* m_scrabbleInput;
    QListWidget* m_scrabbleList;

    // GUI Elements - Game Tab
    QLabel* m_gameScrambledLabel;
    QLineEdit* m_gameInput;
    QLabel* m_gameTimerLabel;
    QLabel* m_gameScoreLabel;
    QPushButton* m_gameStartBtn;
    int m_gameTimeRemaining;
    QTimer* m_gameTimer;
    int m_gameScore;
    std::string m_gameCurrentWord;

    // GUI Elements - Leaderboards
    QListWidget* m_leaderboardList;
    QListWidget* m_achievementsList;
};

#endif // MAIN_WINDOW_H

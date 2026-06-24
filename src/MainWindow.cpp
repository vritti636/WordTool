#include "MainWindow.h"
#include "Logger.h"
#include "Config.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QDateTime>
#include <QScrollBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_darkMode(true), m_boggleTimeRemaining(0), m_boggleScore(0), m_gameScore(0) {
    
    setWindowTitle("WordTool - Advanced Linguistic Suite");
    resize(900, 650);

    initData();
    createTabs();

    m_boggleTimer = new QTimer(this);
    connect(m_boggleTimer, &QTimer::timeout, this, &MainWindow::onBoggleTimerTick);

    m_gameTimer = new QTimer(this);
    connect(m_gameTimer, &QTimer::timeout, this, &MainWindow::onGameTimerTick);

    applyTheme(m_darkMode);
}

void MainWindow::initData() {
    Config& config = Config::getInstance();
    config.load("config.ini");
    std::string dictPath = config.getString("dictionary_path", "data/dictionary_large.txt");
    std::string histPath = config.getString("game_history_path", "data/game_history.txt");

    // Pre-generate dictionary if missing
    std::ifstream checkFile(dictPath);
    if (!checkFile.good()) {
        m_dictMgr.generateDefaultDictionaryFile(dictPath, 100000);
    } else {
        checkFile.close();
    }

    m_dictMgr.loadDictionary(dictPath, m_trie, m_wordSet);
    m_gameMgr.initializeLeaderboard(histPath);
}

void MainWindow::applyTheme(bool darkMode) {
    m_darkMode = darkMode;
    
    QString qss;
    if (darkMode) {
        qss = R"(
            QMainWindow { background-color: #121212; color: #ffffff; }
            QWidget { background-color: #1e1e1e; color: #e0e0e0; font-family: 'Segoe UI', Arial, sans-serif; }
            QTabWidget::pane { border: 1px solid #2d2d2d; background-color: #1e1e1e; border-radius: 8px; }
            QTabBar::tab { background-color: #2b2b2b; color: #b3b3b3; border: 1px solid #2d2d2d; border-bottom-color: none; border-top-left-radius: 6px; border-top-right-radius: 6px; padding: 10px 18px; margin-right: 4px; }
            QTabBar::tab:selected { background-color: #1e1e1e; color: #0d6efd; border-bottom-color: #1e1e1e; font-weight: bold; border-top: 2px solid #0d6efd; }
            QLineEdit { background-color: #2b2b2b; color: #ffffff; border: 1px solid #3d3d3d; border-radius: 6px; padding: 8px; font-size: 13px; selection-background-color: #0d6efd; }
            QLineEdit:focus { border: 1px solid #0d6efd; }
            QPushButton { background-color: #0d6efd; color: #ffffff; border: none; border-radius: 6px; padding: 9px 18px; font-weight: bold; font-size: 13px; }
            QPushButton:hover { background-color: #0b5ed7; }
            QPushButton:pressed { background-color: #0a58ca; }
            QPushButton#themeBtn { background-color: #3d3d3d; color: #ffffff; }
            QListWidget { background-color: #2b2b2b; color: #e0e0e0; border: 1px solid #3d3d3d; border-radius: 6px; padding: 5px; }
            QTableWidget { background-color: #2b2b2b; color: #ffffff; gridline-color: #3d3d3d; border: 1px solid #3d3d3d; border-radius: 6px; }
            QHeaderView::section { background-color: #3d3d3d; color: #ffffff; padding: 6px; border: 1px solid #2d2d2d; font-weight: bold; }
            QLabel { background-color: transparent; font-size: 14px; }
            QSpinBox { background-color: #2b2b2b; color: #ffffff; border: 1px solid #3d3d3d; border-radius: 4px; padding: 4px; }
        )";
        m_themeBtn->setText("☀️ Switch to Light Mode");
    } else {
        qss = R"(
            QMainWindow { background-color: #f8f9fa; color: #212529; }
            QWidget { background-color: #ffffff; color: #212529; font-family: 'Segoe UI', Arial, sans-serif; }
            QTabWidget::pane { border: 1px solid #dee2e6; background-color: #ffffff; border-radius: 8px; }
            QTabBar::tab { background-color: #e9ecef; color: #495057; border: 1px solid #dee2e6; border-bottom-color: none; border-top-left-radius: 6px; border-top-right-radius: 6px; padding: 10px 18px; margin-right: 4px; }
            QTabBar::tab:selected { background-color: #ffffff; color: #0d6efd; border-bottom-color: #ffffff; font-weight: bold; border-top: 2px solid #0d6efd; }
            QLineEdit { background-color: #ffffff; color: #212529; border: 1px solid #ced4da; border-radius: 6px; padding: 8px; font-size: 13px; selection-background-color: #0d6efd; }
            QLineEdit:focus { border: 1px solid #0d6efd; }
            QPushButton { background-color: #0d6efd; color: #ffffff; border: none; border-radius: 6px; padding: 9px 18px; font-weight: bold; font-size: 13px; }
            QPushButton:hover { background-color: #0b5ed7; }
            QPushButton#themeBtn { background-color: #e9ecef; color: #212529; border: 1px solid #ced4da; }
            QListWidget { background-color: #ffffff; color: #212529; border: 1px solid #ced4da; border-radius: 6px; padding: 5px; }
            QTableWidget { background-color: #ffffff; color: #212529; gridline-color: #dee2e6; border: 1px solid #ced4da; border-radius: 6px; }
            QHeaderView::section { background-color: #f8f9fa; color: #212529; padding: 6px; border: 1px solid #dee2e6; font-weight: bold; }
            QLabel { background-color: transparent; font-size: 14px; }
            QSpinBox { background-color: #ffffff; color: #212529; border: 1px solid #ced4da; border-radius: 4px; padding: 4px; }
        )";
        m_themeBtn->setText("🌙 Switch to Dark Mode");
    }
    setStyleSheet(qss);
}

void MainWindow::toggleTheme() {
    applyTheme(!m_darkMode);
}

void MainWindow::createTabs() {
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    
    // Top Bar containing theme toggle and app title
    QHBoxLayout* topLayout = new QHBoxLayout();
    QLabel* titleLabel = new QLabel("WordTool Pro", this);
    titleLabel->setStyleSheet("font-weight: bold; font-size: 20px; color: #0d6efd;");
    
    m_themeBtn = new QPushButton("☀️ Theme", this);
    m_themeBtn->setObjectName("themeBtn");
    connect(m_themeBtn, &QPushButton::clicked, this, &MainWindow::toggleTheme);

    topLayout->addWidget(titleLabel);
    topLayout->addStretch();
    topLayout->addWidget(m_themeBtn);
    mainLayout->addLayout(topLayout);

    m_tabWidget = new QTabWidget(this);
    m_tabWidget->addTab(createTrieTab(), "🔍 Trie Explorer");
    m_tabWidget->addTab(createBoggleTab(), "🎲 Boggle Grid");
    m_tabWidget->addTab(createLadderTab(), "🪜 Word Ladder");
    m_tabWidget->addTab(createScrabbleTab(), "🔠 Scrabble Solver");
    m_tabWidget->addTab(createGameTab(), "🎮 Scramble Challenge");
    m_tabWidget->addTab(createLeaderboardTab(), "🏆 Leaderboard");
    
    mainLayout->addWidget(m_tabWidget);
}

// TRIE EXPLORER TAB
QWidget* MainWindow::createTrieTab() {
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    m_trieStatusLabel = new QLabel("Dictionary Statistics: " + QString::number(m_wordSet.size()) + " loaded words.", tab);
    m_trieStatusLabel->setStyleSheet("font-weight: bold; color: #0d6efd;");
    layout->addWidget(m_trieStatusLabel);

    QHBoxLayout* searchLayout = new QHBoxLayout();
    QLabel* prefixLabel = new QLabel("Autocomplete / Prefix:", tab);
    m_trieInput = new QLineEdit(tab);
    m_trieInput->setPlaceholderText("Type a prefix to see autocomplete results...");
    connect(m_trieInput, &QLineEdit::textChanged, this, &MainWindow::onTrieSearchTextChanged);
    
    searchLayout->addWidget(prefixLabel);
    searchLayout->addWidget(m_trieInput);
    layout->addLayout(searchLayout);

    QHBoxLayout* advancedSearchLayout = new QHBoxLayout();
    
    // Suffix Search Area
    QVBoxLayout* suffixLayout = new QVBoxLayout();
    suffixLayout->addWidget(new QLabel("Suffix Search:", tab));
    QHBoxLayout* suffixInputLayout = new QHBoxLayout();
    m_trieSuffixInput = new QLineEdit(tab);
    m_trieSuffixInput->setPlaceholderText("e.g. ing");
    QPushButton* suffixBtn = new QPushButton("Search Suffix", tab);
    connect(suffixBtn, &QPushButton::clicked, this, &MainWindow::onTrieSuffixSearch);
    suffixInputLayout->addWidget(m_trieSuffixInput);
    suffixInputLayout->addWidget(suffixBtn);
    suffixLayout->addLayout(suffixInputLayout);

    // Fuzzy Search Area
    QVBoxLayout* fuzzyLayout = new QVBoxLayout();
    fuzzyLayout->addWidget(new QLabel("Fuzzy Search (Levenshtein):", tab));
    QHBoxLayout* fuzzyInputLayout = new QHBoxLayout();
    m_trieFuzzyInput = new QLineEdit(tab);
    m_trieFuzzyInput->setPlaceholderText("e.g. computerr");
    m_trieFuzzyDist = new QSpinBox(tab);
    m_trieFuzzyDist->setRange(1, 4);
    m_trieFuzzyDist->setValue(1);
    QPushButton* fuzzyBtn = new QPushButton("Find Closest", tab);
    connect(fuzzyBtn, &QPushButton::clicked, this, &MainWindow::onTrieFuzzySearch);
    fuzzyInputLayout->addWidget(m_trieFuzzyInput);
    fuzzyInputLayout->addWidget(m_trieFuzzyDist);
    fuzzyInputLayout->addWidget(fuzzyBtn);
    fuzzyLayout->addLayout(fuzzyInputLayout);

    advancedSearchLayout->addLayout(suffixLayout);
    advancedSearchLayout->addLayout(fuzzyLayout);
    layout->addLayout(advancedSearchLayout);

    m_trieResultList = new QListWidget(tab);
    layout->addWidget(m_trieResultList);

    return tab;
}

void MainWindow::onTrieSearchTextChanged(const QString& text) {
    m_trieResultList->clear();
    if (text.isEmpty()) return;
    auto words = m_trie.autocomplete(text.toStdString(), 30);
    for (const auto& w : words) {
        m_trieResultList->addItem(QString::fromStdString(w));
    }
}

void MainWindow::onTrieSuffixSearch() {
    m_trieResultList->clear();
    QString suf = m_trieSuffixInput->text();
    if (suf.isEmpty()) return;
    auto words = m_trie.suffixSearch(suf.toStdString(), 30);
    for (const auto& w : words) {
        m_trieResultList->addItem(QString::fromStdString(w));
    }
}

void MainWindow::onTrieFuzzySearch() {
    m_trieResultList->clear();
    QString query = m_trieFuzzyInput->text();
    if (query.isEmpty()) return;
    int dist = m_trieFuzzyDist->value();
    auto words = m_trie.fuzzySearch(query.toStdString(), dist, 30);
    for (const auto& w : words) {
        m_trieResultList->addItem(QString::fromStdString(w));
    }
}

// BOGGLE GRID TAB
QWidget* MainWindow::createBoggleTab() {
    QWidget* tab = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(tab);

    QVBoxLayout* leftSide = new QVBoxLayout();
    m_boggleGrid = new QGridLayout();
    m_boggleGrid->setSpacing(5);
    
    // Generate empty 4x4 initially
    m_boggleLabels.resize(4, std::vector<QLabel*>(4, nullptr));
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            QLabel* l = new QLabel(" ", tab);
            l->setFixedSize(55, 55);
            l->setAlignment(Qt::AlignCenter);
            l->setStyleSheet("border: 2px solid #3d3d3d; border-radius: 8px; font-weight: bold; font-size: 20px; background-color: #2b2b2b; color: #ffffff;");
            m_boggleGrid->addWidget(l, r, c);
            m_boggleLabels[r][c] = l;
        }
    }
    
    leftSide->addLayout(m_boggleGrid);

    QHBoxLayout* boggleActionLayout = new QHBoxLayout();
    m_boggleGenBtn = new QPushButton("Generate 4x4 Board", tab);
    connect(m_boggleGenBtn, &QPushButton::clicked, this, &MainWindow::onBoggleGenerate);
    
    m_boggleSolveBtn = new QPushButton("Solve Board", tab);
    connect(m_boggleSolveBtn, &QPushButton::clicked, this, &MainWindow::onBoggleSolve);
    m_boggleSolveBtn->setEnabled(false);

    boggleActionLayout->addWidget(m_boggleGenBtn);
    boggleActionLayout->addWidget(m_boggleSolveBtn);
    leftSide->addLayout(boggleActionLayout);

    QHBoxLayout* inputLayout = new QHBoxLayout();
    m_boggleInput = new QLineEdit(tab);
    m_boggleInput->setPlaceholderText("Guess a word and press ENTER...");
    m_boggleInput->setEnabled(false);
    connect(m_boggleInput, &QLineEdit::returnPressed, this, &MainWindow::onBoggleGuessSubmit);
    
    inputLayout->addWidget(m_boggleInput);
    leftSide->addLayout(inputLayout);

    m_boggleScoreLabel = new QLabel("Score: 0", tab);
    m_boggleScoreLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #198754;");
    m_boggleTimerLabel = new QLabel("Time Remaining: 60s", tab);
    m_boggleTimerLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #dc3545;");

    QHBoxLayout* statsBar = new QHBoxLayout();
    statsBar->addWidget(m_boggleScoreLabel);
    statsBar->addWidget(m_boggleTimerLabel);
    leftSide->addLayout(statsBar);

    QVBoxLayout* rightSide = new QVBoxLayout();
    rightSide->addWidget(new QLabel("Solved Words:", tab));
    m_boggleSolvedList = new QListWidget(tab);
    rightSide->addWidget(m_boggleSolvedList);

    layout->addLayout(leftSide, 3);
    layout->addLayout(rightSide, 2);

    return tab;
}

void MainWindow::onBoggleGenerate() {
    m_boggleSolvedList->clear();
    m_boggleScore = 0;
    m_boggleScoreLabel->setText("Score: 0");
    m_boggleGuessedWords.clear();

    m_boggleBoard = m_boggleSolver.generateBoard(4, 4);
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            m_boggleLabels[r][c]->setText(QString(m_boggleBoard[r][c]).toUpper());
        }
    }

    m_boggleTimeRemaining = 60;
    m_boggleTimerLabel->setText("Time: 60s");
    m_boggleInput->setEnabled(true);
    m_boggleInput->clear();
    m_boggleInput->setFocus();
    m_boggleSolveBtn->setEnabled(true);
    m_boggleTimer->start(1000);
}

void MainWindow::onBoggleTimerTick() {
    m_boggleTimeRemaining--;
    m_boggleTimerLabel->setText("Time: " + QString::number(m_boggleTimeRemaining) + "s");
    if (m_boggleTimeRemaining <= 0) {
        m_boggleTimer->stop();
        m_boggleInput->setEnabled(false);
        onBoggleSolve();
        QMessageBox::information(this, "Game Over", "Time is up! Let's check the list of all matching words.");
    }
}

void MainWindow::onBoggleGuessSubmit() {
    QString guess = m_boggleInput->text().trimmed().toLower();
    m_boggleInput->clear();
    if (guess.isEmpty()) return;

    std::string word = guess.toStdString();
    
    // Check if guess already submitted
    if (m_boggleGuessedWords.find(word) != m_boggleGuessedWords.end()) {
        return;
    }

    // Solve boggle board temporarily to see if it is valid on grid & dictionary
    auto results = m_boggleSolver.solve(m_trie, m_boggleBoard, 3);
    bool valid = false;
    int points = 0;
    for (const auto& wRes : results.words) {
        if (wRes.word == word) {
            valid = true;
            points = wRes.score;
            break;
        }
    }

    if (valid) {
        m_boggleScore += points;
        m_boggleGuessedWords.insert(word);
        m_boggleScoreLabel->setText("Score: " + QString::number(m_boggleScore));
        m_boggleSolvedList->addItem("[User] " + guess.toUpper() + " (+" + QString::number(points) + ")");
    }
}

void MainWindow::onBoggleSolve() {
    m_boggleTimer->stop();
    m_boggleInput->setEnabled(false);
    m_boggleSolveBtn->setEnabled(false);

    auto results = m_boggleSolver.solve(m_trie, m_boggleBoard, 3);
    
    // Add missing words
    for (const auto& wRes : results.words) {
        if (m_boggleGuessedWords.find(wRes.word) == m_boggleGuessedWords.end()) {
            QListWidgetItem* item = new QListWidgetItem(QString::fromStdString(wRes.word).toUpper() + " (" + QString::number(wRes.score) + " pts)", m_boggleSolvedList);
            item->setForeground(QBrush(QColor("#7f8c8d")));
        }
    }
}

// WORD LADDER TAB
QWidget* MainWindow::createLadderTab() {
    QWidget* tab = new QWidget(this);
    QHBoxLayout* mainLayout = new QHBoxLayout(tab);

    QVBoxLayout* leftPanel = new QVBoxLayout();
    
    QFormLayout* form = new QFormLayout();
    m_ladderStartInput = new QLineEdit(tab);
    m_ladderStartInput->setPlaceholderText("e.g. lead");
    m_ladderTargetInput = new QLineEdit(tab);
    m_ladderTargetInput->setPlaceholderText("e.g. gold");
    
    form->addRow("Start Word:", m_ladderStartInput);
    form->addRow("Target Word:", m_ladderTargetInput);
    leftPanel->addLayout(form);

    QPushButton* compareBtn = new QPushButton("Compare BFS vs Bidirectional BFS vs A*", tab);
    connect(compareBtn, &QPushButton::clicked, this, &MainWindow::onLadderCompare);
    leftPanel->addWidget(compareBtn);

    m_ladderTable = new QTableWidget(3, 3, tab);
    m_ladderTable->setHorizontalHeaderLabels({"Algorithm", "Explored Nodes", "Time (ms)"});
    m_ladderTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_ladderTable->verticalHeader()->setVisible(false);
    m_ladderTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    leftPanel->addWidget(m_ladderTable);

    QVBoxLayout* rightPanel = new QVBoxLayout();
    rightPanel->addWidget(new QLabel("Transformation Path:", tab));
    m_ladderPathList = new QListWidget(tab);
    rightPanel->addWidget(m_ladderPathList);

    mainLayout->addLayout(leftPanel, 3);
    mainLayout->addLayout(rightPanel, 2);

    return tab;
}

void MainWindow::onLadderCompare() {
    m_ladderPathList->clear();
    QString startStr = m_ladderStartInput->text().trimmed().toLower();
    QString targetStr = m_ladderTargetInput->text().trimmed().toLower();

    if (startStr.isEmpty() || targetStr.isEmpty() || startStr.length() != targetStr.length()) {
        QMessageBox::warning(this, "Input Error", "Start and target words must be non-empty and of the SAME length.");
        return;
    }

    std::string start = startStr.toStdString();
    std::string target = targetStr.toStdString();

    auto rBFS = m_ladderSolver.solveBFS(start, target, m_wordSet);
    auto rBiBFS = m_ladderSolver.solveBiBFS(start, target, m_wordSet);
    auto rAStar = m_ladderSolver.solveAStar(start, target, m_wordSet);

    auto updateRow = [&](int row, const WordLadderResult& r) {
        m_ladderTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(r.algorithmName)));
        m_ladderTable->setItem(row, 1, new QTableWidgetItem(QString::number(r.exploredNodes)));
        m_ladderTable->setItem(row, 2, new QTableWidgetItem(QString::number(r.durationMs, 'f', 3)));
    };

    updateRow(0, rBFS);
    updateRow(1, rBiBFS);
    updateRow(2, rAStar);

    if (rBiBFS.path.empty()) {
        m_ladderPathList->addItem("No path exists between these words.");
    } else {
        for (const auto& w : rBiBFS.path) {
            m_ladderPathList->addItem(QString::fromStdString(w).toUpper());
        }
    }
}

// SCRABBLE SOLVER TAB
QWidget* MainWindow::createScrabbleTab() {
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QHBoxLayout* inputLayout = new QHBoxLayout();
    m_scrabbleInput = new QLineEdit(tab);
    m_scrabbleInput->setPlaceholderText("Enter tiles (use '?' for blanks)...");
    QPushButton* solveBtn = new QPushButton("Find Best Words", tab);
    connect(solveBtn, &QPushButton::clicked, this, &MainWindow::onScrabbleSolve);

    inputLayout->addWidget(m_scrabbleInput);
    inputLayout->addWidget(solveBtn);
    layout->addLayout(inputLayout);

    m_scrabbleList = new QListWidget(tab);
    layout->addWidget(m_scrabbleList);

    return tab;
}

void MainWindow::onScrabbleSolve() {
    m_scrabbleList->clear();
    QString tiles = m_scrabbleInput->text().trimmed();
    if (tiles.isEmpty()) return;

    auto results = m_scrabbleSolver.findBestWords(m_trie, tiles.toStdString(), 50);
    for (const auto& r : results) {
        m_scrabbleList->addItem(QString::fromStdString(r.word).toUpper() + " (Score: " + QString::number(r.score) + ")");
    }
}

// SCRAMBLE CHALLENGE TAB
QWidget* MainWindow::createGameTab() {
    QWidget* tab = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(tab);

    QHBoxLayout* header = new QHBoxLayout();
    m_gameScoreLabel = new QLabel("Score: 0", tab);
    m_gameScoreLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #198754;");
    m_gameTimerLabel = new QLabel("Time Remaining: --", tab);
    m_gameTimerLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #dc3545;");
    header->addWidget(m_gameScoreLabel);
    header->addStretch();
    header->addWidget(m_gameTimerLabel);
    layout->addLayout(header);

    m_gameScrambledLabel = new QLabel("Press Start Game to Begin", tab);
    m_gameScrambledLabel->setAlignment(Qt::AlignCenter);
    m_gameScrambledLabel->setStyleSheet("font-size: 26px; font-weight: bold; padding: 20px; color: #0d6efd;");
    layout->addWidget(m_gameScrambledLabel);

    m_gameInput = new QLineEdit(tab);
    m_gameInput->setPlaceholderText("Type answer here...");
    m_gameInput->setEnabled(false);
    connect(m_gameInput, &QLineEdit::returnPressed, this, &MainWindow::onGameSubmit);
    layout->addWidget(m_gameInput);

    m_gameStartBtn = new QPushButton("Start 60s Game", tab);
    connect(m_gameStartBtn, &QPushButton::clicked, this, &MainWindow::onGameStart);
    layout->addWidget(m_gameStartBtn);

    layout->addStretch();
    return tab;
}

void MainWindow::onGameStart() {
    m_gameScore = 0;
    m_gameScoreLabel->setText("Score: 0");
    m_gameTimeRemaining = 60;
    m_gameTimerLabel->setText("Time: 60s");
    
    m_gameStartBtn->setEnabled(false);
    m_gameInput->setEnabled(true);
    m_gameInput->clear();
    m_gameInput->setFocus();
    
    // Pick first word
    std::vector<std::string> words(m_wordSet.begin(), m_wordSet.end());
    m_gameCurrentWord = m_gameMgr.getRandomWord(words, Difficulty::EASY);
    std::string scrambled = m_gameMgr.scrambleWord(m_gameCurrentWord);
    m_gameScrambledLabel->setText(QString::fromStdString(scrambled).toUpper());

    m_gameTimer->start(1000);
}

void MainWindow::onGameTimerTick() {
    m_gameTimeRemaining--;
    m_gameTimerLabel->setText("Time: " + QString::number(m_gameTimeRemaining) + "s");
    if (m_gameTimeRemaining <= 0) {
        m_gameTimer->stop();
        m_gameInput->setEnabled(false);
        m_gameStartBtn->setEnabled(true);
        m_gameScrambledLabel->setText("Game Over!");
        
        m_gameMgr.addLeaderboardEntry("Local User", m_gameScore, "Timed Challenge");
        QMessageBox::information(this, "Game Over", "Your final score is " + QString::number(m_gameScore) + "!");
    }
}

void MainWindow::onGameSubmit() {
    QString guess = m_gameInput->text().trimmed().toLower();
    m_gameInput->clear();
    if (guess.isEmpty()) return;

    if (guess.toStdString() == m_gameCurrentWord) {
        m_gameScore += 10;
        m_gameScoreLabel->setText("Score: " + QString::number(m_gameScore));
        m_gameMgr.unlockAchievement("first_win");

        // Pick next word
        std::vector<std::string> words(m_wordSet.begin(), m_wordSet.end());
        m_gameCurrentWord = m_gameMgr.getRandomWord(words, Difficulty::EASY);
        std::string scrambled = m_gameMgr.scrambleWord(m_gameCurrentWord);
        m_gameScrambledLabel->setText(QString::fromStdString(scrambled).toUpper());
    }
}

// LEADERBOARD TAB
QWidget* MainWindow::createLeaderboardTab() {
    QWidget* tab = new QWidget(this);
    QHBoxLayout* layout = new QHBoxLayout(tab);

    QVBoxLayout* leftPanel = new QVBoxLayout();
    leftPanel->addWidget(new QLabel("Leaderboard - Timed Challenge:", tab));
    m_leaderboardList = new QListWidget(tab);
    leftPanel->addWidget(m_leaderboardList);

    // Refresh Leaderboard
    auto entries = m_gameMgr.getTopScores("Timed Challenge", 10);
    for (const auto& entry : entries) {
        m_leaderboardList->addItem(QString::fromStdString(entry.playerName) + " : " + QString::number(entry.score) + " pts (" + QString::fromStdString(entry.timestamp) + ")");
    }

    QVBoxLayout* rightPanel = new QVBoxLayout();
    rightPanel->addWidget(new QLabel("Achievements Unlocked:", tab));
    m_achievementsList = new QListWidget(tab);
    rightPanel->addWidget(m_achievementsList);

    // Refresh Achievements
    for (const auto& ach : m_gameMgr.getAchievements()) {
        m_achievementsList->addItem((ach.unlocked ? "[✔] " : "[ ] ") + QString::fromStdString(ach.title) + " - " + QString::fromStdString(ach.description));
    }

    layout->addLayout(leftPanel);
    layout->addLayout(rightPanel);

    return tab;
}

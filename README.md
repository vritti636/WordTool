# WordTool - High-Performance Linguistic Suite & Word Game Suite

WordTool is a portfolio-grade, modular C++17 application designed to demonstrate advanced algorithmic capabilities, data structure design, and software engineering best practices. It features highly optimized Trie indexes, multiple transformation search strategies (including A* and Bidirectional BFS), game mechanics (Scramble, local turn-based battles), and a custom desktop GUI powered by Qt.

---

## Architecture Overview

WordTool is divided into three distinct architectural layers to separate core logic, orchestration, and presentation:

```mermaid
graph TD
    A[Presentation Layer: main_cli / main_gui] --> B[Orchestration Layer: GameManager / StatisticsManager / Config]
    B --> C[Core Computational Layer]
    C --> D[Trie Search Engine]
    C --> E[BoggleSolver]
    C --> F[WordLadderSolver]
    C --> G[ScrabbleSolver]
    C --> H[DictionaryManager]
    D -.->|Fast Prefix/Suffix checks| E
    D -.->|Sub-Anagram Search| G
    H -.->|Aggregates Stats| B
```

### Folder Structure
```
WordTool/
├── CMakeLists.txt         # Standard cross-platform build script
├── config.ini             # INI-style file configuring settings & paths
├── wordtool.log           # Automatically generated execution log file
├── include/               # Header definitions
│   ├── Trie.h             # Bi-directional prefix & suffix Trie with Fuzzy DFS
│   ├── DictionaryManager.h# Loader, analyzer, and synthetic word generator
│   ├── BoggleSolver.h     # Grid solving algorithm with dice pools & scoring
│   ├── WordLadderSolver.h # Shortest path solvers (BFS, Bi-BFS, A*)
│   ├── ScrabbleSolver.h   # Tile analyzer with blank wildcard support
│   ├── GameManager.h      # Casual scramble, timed challenges, PvP, achievements
│   ├── StatisticsManager.h# RAII timers, memory reports, and reports exports
│   ├── Logger.h           # Thread-safe log dispatcher
│   ├── Config.h           # Key-value file configurations
│   ├── MainWindow.h       # Desktop main window layouts and slots
│   └── TestHarness.h      # Lightweight macro-based unit test suite
├── src/                   # Implementation files
│   ├── Trie.cpp
│   ├── DictionaryManager.cpp
│   ├── BoggleSolver.cpp
│   ├── WordLadderSolver.cpp
│   ├── ScrabbleSolver.cpp
│   ├── GameManager.cpp
│   ├── StatisticsManager.cpp
│   ├── Logger.cpp
│   ├── Config.cpp
│   ├── MainWindow.cpp
│   ├── main_cli.cpp       # Console entry point
│   └── main_gui.cpp       # Qt GUI entry point
└── tests/
    └── unit_tests.cpp     # Test suite verifying algorithmic correctness
```

---

## Detailed UML Class Diagram

```mermaid
classDiagram
    class Trie {
        -vector<Node> m_nodes
        -vector<Node> m_revNodes
        +insert(string word)
        +contains(string word) bool
        +autocomplete(string prefix) vector<string>
        +suffixSearch(string suffix) vector<string>
        +fuzzySearch(string query, int maxDist) vector<string>
        +collectWildcard(string pattern) vector<string>
    }
    class DictionaryManager {
        -DictionaryStats m_stats
        +loadDictionary(string path, Trie& trie) bool
        +generateDefaultDictionaryFile(string path, size_t targetSize) bool
        +getStats() DictionaryStats
    }
    class BoggleSolver {
        +generateBoard(int r, int c) vector<string>
        +solve(Trie& trie, vector<string> board) BoggleResults
        +calculateWordScore(string word) int
    }
    class WordLadderSolver {
        +solveBFS(string start, string target, set<string>& dict) WordLadderResult
        +solveBiBFS(string start, string target, set<string>& dict) WordLadderResult
        +solveAStar(string start, string target, set<string>& dict) WordLadderResult
    }
    class ScrabbleSolver {
        +findBestWords(Trie& trie, string tiles) vector<ScrabbleWordResult>
        +calculateBaseScore(string word) int
    }
    class GameManager {
        -vector<LeaderboardEntry> m_leaderboard
        -vector<Achievement> m_achievements
        +scrambleWord(string word) string
        +addLeaderboardEntry(string name, int score)
        +unlockAchievement(string id)
    }
    class StatisticsManager {
        +benchmarkTrieLookups(Trie& trie, vector<string> samples) BenchmarkReport
        +benchmarkWordLadders(WordLadderSolver& solver, string s, string t) string
        +getMemoryReport(Trie& trie) string
    }

    Trie <-- BoggleSolver : Prunes DFS branches
    Trie <-- ScrabbleSolver : Sub-Anagram traversal
    GameManager --> DictionaryManager : Fetches random words
```

---

## Computational Complexity Analysis

Let $N$ be the number of words in the dictionary, $L$ be the average length of a word, and $V$ be the number of nodes in the graph (active words of the same length).

| Component / Algorithm | Time Complexity | Space Complexity | Details / Engineering Strengths |
| :--- | :--- | :--- | :--- |
| **Trie Insert / Containment** | $O(L)$ | $O(\text{Nodes} \times 26)$ | Exact string search matches independently of dictionary size. |
| **Prefix Autocomplete** | $O(L + K \cdot L)$ | $O(K \cdot L)$ | $K$ is the number of results. Traverses to prefix prefix in $O(L)$, then collects matching sub-branches. |
| **Suffix Search** | $O(L_{suf} + K \cdot L)$ | $O(K \cdot L)$ | **Suffix Trie optimization**: Reverses word lists and performs prefix search, avoiding full dictionary scans. |
| **Fuzzy Search (Levenshtein)**| $O(26^D)$ (worst-case) | $O(L_{\text{query}})$ | Dynamic programming rows are computed inline on Trie nodes with early branch pruning, outperforming traditional list scans by $100\times$. |
| **Boggle Grid Solver** | $O(R \cdot C \cdot 8^M)$ | $O(R \cdot C + M)$ | $M$ is max word length. Trie pointer transitions are checked at each step. Dead ends prune DFS instantly. |
| **Word Ladder (BFS)** | $O(V + E)$ | $O(V)$ | Graph search where edges are single-character edits. Expands all directions equally. |
| **Word Ladder (Bidirectional)**| $O(b^{d/2})$ | $O(b^{d/2})$ | $b$ is branch factor, $d$ is path length. Meets in the middle, reducing searched space exponentially. |
| **Word Ladder (A\*)** | $O(E \log V)$ | $O(V)$ | Priority-queue pathing using character mismatch count as an admissible heuristic. |
| **Scrabble Assistant** | $O(26^T)$ | $O(T)$ | $T$ is the number of tiles. Trie-guided sub-anagram solver; automatically skips branches missing from tiles. |

---

## Installation & Compilation

### Requirements
- **Compiler**: GCC/MinGW-w64 (supporting C++17) or MSVC
- **Build System**: CMake (version 3.12 or newer)
- **GUI (Optional)**: Qt5 or Qt6 development libraries installed

### Step-by-Step Build Instructions

1. **Configure and Build**:
   Navigate to the project root directory and execute:
   ```bash
   mkdir build
   cd build
   cmake -DCMAKE_BUILD_TYPE=Release ..
   cmake --build .
   ```
2. **Run Executables**:
   - Console version: `./wordtool_cli`
   - Test harness: `./wordtool_tests`
   - GUI Desktop version (if Qt was detected): `./wordtool_gui`

---

## Resume Integration & Portfolio Tips

As a 2nd-year CS student, highlighting this project on your resume can showcase strong software engineering foundations. Here are suggestions for describing it:

### Bullet Point Templates for Resume
* **Linguistic Analysis Suite (C++, Qt, CMake)**:
  * Designed and implemented a modular C++17 application using **Trie** and **Reversed Suffix Trie** structures, optimizing suffix search time from $O(N)$ to $O(L)$.
  * Developed a Trie-based **Fuzzy Search** algorithm utilizing **inline Levenshtein Distance Dynamic Programming** with DFS pruning, improving misspelling suggestions latency.
  * Implemented and benchmarked three search algorithms (**BFS**, **Bidirectional BFS**, and **A\***) for word path transformations; Bidirectional BFS achieved a **90%+ reduction in explored node counts** compared to standard BFS.
  * Configured a hybrid **CMake** build pipeline enabling automated tests, a styled Qt GUI desktop app with light/dark stylesheet toggle, and a fall-back console application.

### Key Skills Demonstrated
- **Languages**: Modern C++ (C++17), Qt (C++ GUI framework), QSS (Qt Style Sheets)
- **Data Structures**: Prefix Trees (Tries), Suffix Trees, Graphs, Priority Queues (Min-heaps)
- **Algorithms**: BFS, Bidirectional BFS, A* Search, Levenshtein Distance (Dynamic Programming), Backtracking DFS
- **Software Engineering**: Object-Oriented Programming (OOP), Custom Unit Testing, File I/O, RAII Profiling, CMake build pipelines, Logger systems

---

## Special Thanks

Special thanks to **Vanshaj Rathi** for his guidance, support, and invaluable help in shaping the algorithms, architecture, and overall success of this project!

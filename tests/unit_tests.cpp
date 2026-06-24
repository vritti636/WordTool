#include "TestHarness.h"
#include "Trie.h"
#include "BoggleSolver.h"
#include "WordLadderSolver.h"
#include "ScrabbleSolver.h"
#include "Config.h"
#include <unordered_set>

TEST_CASE(TrieBasicOperations) {
    Trie trie;
    ASSERT_FALSE(trie.contains("hello"));
    trie.insert("hello");
    ASSERT_TRUE(trie.contains("hello"));
    ASSERT_TRUE(trie.contains("HELLO")); // Normalization check
    ASSERT_FALSE(trie.contains("hell"));
    trie.insert("hell");
    ASSERT_TRUE(trie.contains("hell"));
}

TEST_CASE(TrieAutocomplete) {
    Trie trie;
    trie.insert("app");
    trie.insert("apple");
    trie.insert("apply");
    trie.insert("apricot");
    trie.insert("banana");

    auto results = trie.autocomplete("app");
    ASSERT_EQ(results.size(), 3);
    ASSERT_STR_EQ(results[0], "app"); // Ordered by length
    ASSERT_STR_EQ(results[1], "apple");
    ASSERT_STR_EQ(results[2], "apply");
}

TEST_CASE(TrieSuffixSearch) {
    Trie trie;
    trie.insert("walk");
    trie.insert("walking");
    trie.insert("talking");
    trie.insert("king");
    trie.insert("kind");

    auto results = trie.suffixSearch("ing");
    ASSERT_EQ(results.size(), 3);
    // ordered by length
    ASSERT_STR_EQ(results[0], "king");
    ASSERT_STR_EQ(results[1], "talking");
    ASSERT_STR_EQ(results[2], "walking");
}

TEST_CASE(TrieFuzzySearch) {
    Trie trie;
    trie.insert("cat");
    trie.insert("cap");
    trie.insert("car");
    trie.insert("cart");
    trie.insert("dog");

    // Edit distance 1 from "cag"
    auto results = trie.fuzzySearch("cag", 1);
    ASSERT_EQ(results.size(), 3); // cat, cap, car
}

TEST_CASE(TrieWildcardSearch) {
    Trie trie;
    trie.insert("cat");
    trie.insert("cap");
    trie.insert("cut");
    trie.insert("coat");
    trie.insert("dog");

    auto results = trie.collectWildcard("c?t");
    ASSERT_EQ(results.size(), 2); // cat, cut
}

TEST_CASE(ScrabbleScoringAndSolver) {
    ASSERT_EQ(ScrabbleSolver::calculateBaseScore("cat"), 5); // c(3) + a(1) + t(1)
    ASSERT_EQ(ScrabbleSolver::calculateBaseScore("quiz"), 22); // q(10) + u(1) + i(1) + z(10)

    Trie trie;
    trie.insert("cat");
    trie.insert("act");
    trie.insert("bat");
    trie.insert("bar");
    trie.insert("cabin");

    ScrabbleSolver solver;
    // With tiles "act", we can form "cat" and "act"
    auto results = solver.findBestWords(trie, "act");
    ASSERT_EQ(results.size(), 2);

    // With tiles "ba?", we can form "bat" (using '?' for 't' -> score 3+1+0=4) 
    // or "bar" (using '?' for 'r' -> score 3+1+0=4)
    auto resultsBlank = solver.findBestWords(trie, "ba?");
    ASSERT_EQ(resultsBlank.size(), 2);
    ASSERT_EQ(resultsBlank[0].score, 4); // score should exclude the blank tile value
}

TEST_CASE(BoggleSolverDFS) {
    Trie trie;
    trie.insert("cat");
    trie.insert("oat");
    trie.insert("car");
    trie.insert("dog");

    std::vector<std::string> board = {
        "ca",
        "to"
    };

    BoggleSolver solver;
    auto res = solver.solve(trie, board, 3);
    // we can form "cat" (c->a->t), "oat" (o->a->t)
    // we cannot form "dog"
    ASSERT_EQ(res.words.size(), 2);
    ASSERT_STR_EQ(res.words[0].word, "cat"); // cat (score 1)
}

TEST_CASE(WordLadderSolvers) {
    std::unordered_set<std::string> dict = {"cat", "cot", "dot", "dog", "cog", "log"};
    WordLadderSolver solver;

    auto resBFS = solver.solveBFS("cat", "dog", dict);
    ASSERT_EQ(resBFS.path.size(), 4); // cat -> cot -> dot -> dog
    ASSERT_STR_EQ(resBFS.path[0], "cat");
    ASSERT_STR_EQ(resBFS.path[3], "dog");

    auto resBiBFS = solver.solveBiBFS("cat", "dog", dict);
    ASSERT_EQ(resBiBFS.path.size(), 4);
    ASSERT_STR_EQ(resBiBFS.path[0], "cat");
    ASSERT_STR_EQ(resBiBFS.path[3], "dog");

    auto resAStar = solver.solveAStar("cat", "dog", dict);
    ASSERT_EQ(resAStar.path.size(), 4);
    ASSERT_STR_EQ(resAStar.path[0], "cat");
    ASSERT_STR_EQ(resAStar.path[3], "dog");
}

int main() {
    bool success = TestRegistry::getInstance().runAll();
    return success ? 0 : 1;
}

#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include <string>
#include <vector>
#include <unordered_set>
#include <random>

enum class Difficulty {
    EASY,
    MEDIUM,
    HARD
};

struct LeaderboardEntry {
    std::string playerName;
    int score;
    std::string gameMode;
    std::string timestamp;
};

struct Achievement {
    std::string id;
    std::string title;
    std::string description;
    bool unlocked = false;
};

class GameManager {
public:
    GameManager();
    ~GameManager() = default;

    // Game modes setup
    void initializeLeaderboard(const std::string& filepath);
    bool saveLeaderboard() const;

    // Scramble Game helpers
    std::string getRandomWord(const std::vector<std::string>& dict, Difficulty diff);
    std::string scrambleWord(const std::string& word);
    
    // Leaderboard management
    void addLeaderboardEntry(const std::string& name, int score, const std::string& mode);
    std::vector<LeaderboardEntry> getTopScores(const std::string& mode, size_t limit = 10) const;

    // Achievements
    void unlockAchievement(const std::string& id);
    std::vector<Achievement> getAchievements() const;

private:
    std::string m_historyFile;
    std::vector<LeaderboardEntry> m_leaderboard;
    std::vector<Achievement> m_achievements;
    std::mt19937 m_rng;

    void loadLeaderboard();
};

#endif // GAME_MANAGER_H

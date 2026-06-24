#include "GameManager.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <chrono>
#include <iomanip>

GameManager::GameManager() {
    unsigned seed = static_cast<unsigned>(std::chrono::system_clock::now().time_since_epoch().count());
    m_rng.seed(seed);

    // Initialize list of achievements
    m_achievements = {
        {"first_win", "First Victory", "Correctly solve your first scrambled word puzzle.", false},
        {"speed_demon", "Speed Demon", "Score 50 or more points in the Timed Challenge mode.", false},
        {"hard_solver", "Word Wizard", "Solve a scrambled word on Hard difficulty.", false},
        {"pvp_gladiator", "Local Gladiator", "Complete a Local PvP Word Battle.", false}
    };
}

void GameManager::initializeLeaderboard(const std::string& filepath) {
    m_historyFile = filepath;
    loadLeaderboard();
}

void GameManager::loadLeaderboard() {
    m_leaderboard.clear();
    std::ifstream file(m_historyFile);
    if (!file.is_open()) {
        Logger::getInstance().info("GameManager", "No leaderboard file found. Starting fresh.");
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string name, scoreStr, mode, timestamp;
        
        if (std::getline(ss, name, ',') &&
            std::getline(ss, scoreStr, ',') &&
            std::getline(ss, mode, ',') &&
            std::getline(ss, timestamp)) {
            
            try {
                int score = std::stoi(scoreStr);
                m_leaderboard.push_back({name, score, mode, timestamp});
            } catch (...) {
                continue;
            }
        }
    }
    file.close();
    Logger::getInstance().info("GameManager", "Loaded " + std::to_string(m_leaderboard.size()) + " leaderboard records.");
}

bool GameManager::saveLeaderboard() const {
    if (m_historyFile.empty()) return false;
    
    std::ofstream file(m_historyFile);
    if (!file.is_open()) {
        Logger::getInstance().error("GameManager", "Failed to save leaderboard to " + m_historyFile);
        return false;
    }

    for (const auto& entry : m_leaderboard) {
        file << entry.playerName << "," << entry.score << "," << entry.gameMode << "," << entry.timestamp << "\n";
    }
    file.close();
    Logger::getInstance().info("GameManager", "Saved leaderboard entries successfully.");
    return true;
}

std::string GameManager::getRandomWord(const std::vector<std::string>& dict, Difficulty diff) {
    if (dict.empty()) return "";

    std::vector<std::string> candidates;
    for (const auto& w : dict) {
        size_t len = w.size();
        if (diff == Difficulty::EASY && len >= 4 && len <= 5) {
            candidates.push_back(w);
        } else if (diff == Difficulty::MEDIUM && len >= 6 && len <= 7) {
            candidates.push_back(w);
        } else if (diff == Difficulty::HARD && len >= 8) {
            candidates.push_back(w);
        }
    }

    // Fallback if no matching lengths
    if (candidates.empty()) {
        candidates = dict;
    }

    std::uniform_int_distribution<size_t> dist(0, candidates.size() - 1);
    return candidates[dist(m_rng)];
}

std::string GameManager::scrambleWord(const std::string& word) {
    std::string scrambled = word;
    if (scrambled.size() <= 1) return scrambled;

    for (int i = 0; i < 20; ++i) {
        std::shuffle(scrambled.begin(), scrambled.end(), m_rng);
        if (scrambled != word) return scrambled;
    }

    // If still matches, force rotate
    std::rotate(scrambled.begin(), scrambled.begin() + 1, scrambled.end());
    return scrambled;
}

void GameManager::addLeaderboardEntry(const std::string& name, int score, const std::string& mode) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    struct tm buf = {};
    struct tm* timeinfo = std::localtime(&in_time_t);
    if (timeinfo) {
        buf = *timeinfo;
    }
    ss << std::put_time(&buf, "%Y-%m-%d %H:%M:%S");

    m_leaderboard.push_back({name, score, mode, ss.str()});
    
    // Check points milestone achievement
    if (mode == "Timed Challenge" && score >= 50) {
        unlockAchievement("speed_demon");
    }

    saveLeaderboard();
}

std::vector<LeaderboardEntry> GameManager::getTopScores(const std::string& mode, size_t limit) const {
    std::vector<LeaderboardEntry> filtered;
    for (const auto& entry : m_leaderboard) {
        if (entry.gameMode == mode) {
            filtered.push_back(entry);
        }
    }

    // Sort descending by score
    std::sort(filtered.begin(), filtered.end(), [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
        return a.score > b.score;
    });

    if (filtered.size() > limit) {
        filtered.resize(limit);
    }
    return filtered;
}

void GameManager::unlockAchievement(const std::string& id) {
    for (auto& ach : m_achievements) {
        if (ach.id == id) {
            if (!ach.unlocked) {
                ach.unlocked = true;
                Logger::getInstance().info("GameManager", "ACHIEVEMENT UNLOCKED: " + ach.title + " - " + ach.description);
            }
            break;
        }
    }
}

std::vector<Achievement> GameManager::getAchievements() const {
    return m_achievements;
}

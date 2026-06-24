#include "Config.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iostream>

Config::Config() {
    // Standard defaults
    m_settings["dictionary_path"] = "data/dictionary_large.txt";
    m_settings["game_history_path"] = "data/game_history.txt";
    m_settings["boggle_size"] = "4";
    m_settings["game_duration_sec"] = "60";
    m_settings["theme"] = "dark";
}

Config& Config::getInstance() {
    static Config instance;
    return instance;
}

static inline std::string trim(std::string s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
    return s;
}

bool Config::load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue; // Skip comments and empty lines
        }

        size_t delimiterPos = line.find('=');
        if (delimiterPos != std::string::npos) {
            std::string key = trim(line.substr(0, delimiterPos));
            std::string value = trim(line.substr(delimiterPos + 1));
            if (!key.empty()) {
                m_settings[key] = value;
            }
        }
    }
    return true;
}

bool Config::save(const std::string& filepath) {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        return false;
    }

    file << "# WordTool Configuration File\n\n";
    for (const auto& pair : m_settings) {
        file << pair.first << " = " << pair.second << "\n";
    }
    return true;
}

std::string Config::getString(const std::string& key, const std::string& defaultVal) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        return it->second;
    }
    return defaultVal;
}

int Config::getInt(const std::string& key, int defaultVal) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        try {
            return std::stoi(it->second);
        } catch (...) {
            return defaultVal;
        }
    }
    return defaultVal;
}

bool Config::getBool(const std::string& key, bool defaultVal) const {
    auto it = m_settings.find(key);
    if (it != m_settings.end()) {
        std::string val = it->second;
        std::transform(val.begin(), val.end(), val.begin(), [](unsigned char c) {
            return std::tolower(c);
        });
        if (val == "true" || val == "1" || val == "yes" || val == "on") {
            return true;
        }
        if (val == "false" || val == "0" || val == "no" || val == "off") {
            return false;
        }
    }
    return defaultVal;
}

void Config::setString(const std::string& key, const std::string& value) {
    m_settings[key] = value;
}

void Config::setInt(const std::string& key, int value) {
    m_settings[key] = std::to_string(value);
}

void Config::setBool(const std::string& key, bool value) {
    m_settings[key] = value ? "true" : "false";
}

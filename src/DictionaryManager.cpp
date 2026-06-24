#include "DictionaryManager.h"
#include "Logger.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <random>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

DictionaryManager::DictionaryManager() {}

bool DictionaryManager::loadDictionary(const std::string& filepath, Trie& trie, std::unordered_set<std::string>& wordSet) {
    Logger::getInstance().info("DictionaryManager", "Loading dictionary from " + filepath);
    
    std::ifstream file(filepath);
    if (!file.is_open()) {
        Logger::getInstance().warn("DictionaryManager", "Could not open dictionary file: " + filepath);
        return false;
    }

    std::vector<std::string> loadedWords;
    std::string line;
    while (std::getline(file, line)) {
        std::string word = Trie::normalize(line);
        if (!word.empty()) {
            trie.insert(word);
            wordSet.insert(word);
            loadedWords.push_back(word);
        }
    }

    file.close();

    if (loadedWords.empty()) {
        Logger::getInstance().warn("DictionaryManager", "Dictionary file was empty: " + filepath);
        return false;
    }

    calculateStats(loadedWords);
    Logger::getInstance().info("DictionaryManager", "Successfully loaded " + std::to_string(loadedWords.size()) + " words.");
    return true;
}

bool DictionaryManager::generateDefaultDictionaryFile(const std::string& filepath, size_t targetSize) {
    Logger::getInstance().info("DictionaryManager", "Generating default dictionary at " + filepath + " with target size " + std::to_string(targetSize));
    
    // Create directory if it does not exist using lightweight direct.h/sys/stat.h
    size_t lastSlash = filepath.find_last_of("/\\");
    if (lastSlash != std::string::npos) {
        std::string dir = filepath.substr(0, lastSlash);
#ifdef _WIN32
        _mkdir(dir.c_str());
#else
        mkdir(dir.c_str(), 0777);
#endif
    }

    std::ofstream file(filepath);
    if (!file.is_open()) {
        Logger::getInstance().error("DictionaryManager", "Failed to create dictionary file: " + filepath);
        return false;
    }

    std::vector<std::string> seeds = {
        "abandon", "ability", "able", "about", "above", "abroad", "absence", "absolute", "absorb", "abuse",
        "academic", "accept", "access", "accident", "accompany", "accomplish", "accord", "account", "accurate", "accuse",
        "achieve", "acid", "acknowledge", "acquire", "across", "act", "action", "active", "activist", "activity",
        "actor", "actress", "actual", "actually", "adapt", "add", "addition", "additional", "address", "adequate",
        "adjust", "administration", "administrator", "admire", "admission", "admit", "adolescent", "adopt", "adult", "advance",
        "advantage", "adventure", "advertising", "advice", "advise", "adviser", "advocate", "affair", "affect", "afford",
        "afraid", "after", "afternoon", "again", "against", "age", "agency", "agenda", "agent", "aggressive",
        "agree", "agreement", "agricultural", "agriculture", "ahead", "aid", "aide", "aim", "air", "aircraft",
        "airline", "airport", "alarm", "album", "alcohol", "alive", "all", "alliance", "allow", "ally",
        "almost", "alone", "along", "already", "also", "alter", "alternative", "although", "always", "amazing",
        "ambassador", "ambition", "amend", "amendment", "amid", "among", "amount", "analysis", "analyst", "analyze",
        "ancient", "and", "anger", "angle", "angry", "animal", "anniversary", "announce", "annual", "another",
        "answer", "anticipate", "anxiety", "any", "anybody", "anymore", "anyone", "anything", "anyway", "anywhere",
        "apart", "apartment", "apologize", "apparent", "apparently", "appeal", "appear", "appearance", "apple", "application",
        "apply", "appoint", "appointment", "appreciate", "approach", "appropriate", "approval", "approve", "approximate", "architect",
        "area", "argue", "argument", "arise", "arm", "armed", "army", "around", "arrange", "arrangement",
        "arrest", "arrival", "arrive", "art", "article", "artist", "artistic", "aside", "ask", "asleep",
        "aspect", "assault", "assert", "assess", "assessment", "asset", "assign", "assignment", "assist", "assistance",
        "assistant", "associate", "association", "assume", "assumption", "assure", "athlete", "athletic", "atmosphere", "attach",
        "attack", "attempt", "attend", "attendance", "attention", "attitude", "attorney", "attract", "attractive", "attribute",
        "audience", "audio", "author", "authority", "auto", "available", "average", "avoid", "award", "aware",
        "awareness", "away", "awful", "baby", "back", "background", "bad", "badly", "bag", "bake",
        "balance", "ball", "ban", "band", "bank", "bar", "barely", "barrel", "barrier", "base",
        "baseball", "basic", "basically", "basis", "basket", "basketball", "battery", "battle", "beach", "beam",
        "bean", "bear", "beard", "beast", "beat", "beautiful", "beauty", "because", "become", "bed",
        "bedroom", "beer", "before", "beg", "begin", "beginning", "behavior", "behind", "being", "belief",
        "believe", "bell", "belong", "below", "belt", "bench", "bend", "beneath", "benefit", "beside",
        "besides", "best", "bet", "better", "between", "beyond", "bible", "bicycle", "bid", "big",
        "bike", "bill", "billion", "bind", "biography", "biological", "biology", "bird", "birth", "birthday",
        "bit", "bite", "black", "blade", "blame", "blank", "blanket", "blast", "blend", "bless",
        "blind", "blink", "block", "blood", "bloody", "blow", "blue", "board", "boast", "boat",
        "body", "boil", "bold", "bolt", "bomb", "bond", "bone", "bonus", "book", "boom",
        "boost", "boot", "border", "bored", "boring", "born", "borrow", "boss", "both", "bother",
        "bottle", "bottom", "bounce", "bound", "boundary", "bow", "bowl", "box", "boy", "boyfriend",
        "brain", "brake", "branch", "brand", "brave", "bread", "break", "breakfast", "breast", "breath",
        "breathe", "breeze", "brick", "bridge", "brief", "briefly", "bright", "brilliant", "bring", "broad",
        "broke", "broken", "bronze", "brother", "brown", "brush", "bubble", "bucket", "budget", "build",
        "builder", "building", "bulb", "bulk", "bull", "bullet", "bunch", "burden", "bureau", "burn",
        "burst", "bury", "bus", "bush", "business", "busy", "but", "butter", "button", "buy",
        "buyer", "cabin", "cable", "cake", "calculate", "calendar", "call", "calm", "camera", "camp",
        "campaign", "campus", "can", "cancel", "cancer", "candidate", "candle", "candy", "cane", "canvas"
    };

    std::vector<std::string> prefixes = {
        "un", "re", "in", "im", "dis", "pre", "post", "mis", "de", "sub",
        "over", "under", "super", "inter", "auto", "micro", "macro", "tele", "eco", "neo",
        "hyper", "semi", "multi", "trans", "non", "anti", "co", "pro", "en", "em"
    };

    std::vector<std::string> suffixes = {
        "ing", "ed", "er", "est", "ly", "y", "able", "ible", "ment", "ness",
        "ity", "tion", "sion", "al", "ous", "ful", "less", "ize", "ify", "ist",
        "ism", "ship", "hood", "age", "ance", "ence", "ive", "ic", "ish", "some"
    };

    std::unordered_set<std::string> uniqueWords;
    uniqueWords.reserve(targetSize * 2);

    for (const auto& w : seeds) {
        uniqueWords.insert(Trie::normalize(w));
    }

    for (const auto& w : seeds) {
        for (const auto& suf : suffixes) {
            if (uniqueWords.size() >= targetSize) break;
            uniqueWords.insert(Trie::normalize(w + suf));
        }
        if (uniqueWords.size() >= targetSize) break;
    }

    for (const auto& pre : prefixes) {
        for (const auto& w : seeds) {
            if (uniqueWords.size() >= targetSize) break;
            uniqueWords.insert(Trie::normalize(pre + w));
        }
        if (uniqueWords.size() >= targetSize) break;
    }

    for (const auto& pre : prefixes) {
        for (const auto& w : seeds) {
            for (const auto& suf : suffixes) {
                if (uniqueWords.size() >= targetSize) break;
                uniqueWords.insert(Trie::normalize(pre + w + suf));
            }
            if (uniqueWords.size() >= targetSize) break;
        }
        if (uniqueWords.size() >= targetSize) break;
    }

    std::mt19937 rng(42);
    while (uniqueWords.size() < targetSize) {
        std::uniform_int_distribution<size_t> dist(0, seeds.size() - 1);
        std::string word = seeds[dist(rng)] + seeds[dist(rng)];
        if (word.size() <= 20) {
            uniqueWords.insert(Trie::normalize(word));
        }
    }

    std::vector<std::string> sortedWords(uniqueWords.begin(), uniqueWords.end());
    std::sort(sortedWords.begin(), sortedWords.end());

    for (const auto& w : sortedWords) {
        file << w << "\n";
    }

    file.close();
    Logger::getInstance().info("DictionaryManager", "Generated " + std::to_string(sortedWords.size()) + " words at " + filepath);
    return true;
}

const DictionaryStats& DictionaryManager::getStats() const {
    return m_stats;
}

void DictionaryManager::calculateStats(const std::vector<std::string>& words) {
    if (words.empty()) {
        m_stats = DictionaryStats();
        return;
    }

    m_stats.totalWords = words.size();
    size_t totalLength = 0;
    m_stats.longestWord = words[0];
    m_stats.shortestWord = words[0];
    m_stats.letterFrequencies.clear();

    for (const auto& word : words) {
        totalLength += word.size();
        
        if (word.size() > m_stats.longestWord.size()) {
            m_stats.longestWord = word;
        }
        if (word.size() < m_stats.shortestWord.size()) {
            m_stats.shortestWord = word;
        }

        for (char ch : word) {
            m_stats.letterFrequencies[ch]++;
        }
    }

    m_stats.averageWordLength = static_cast<double>(totalLength) / words.size();
}

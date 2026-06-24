#include "Logger.h"
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger() : m_consoleEnabled(true), m_minLevel(LogLevel::INFO) {
    // Open default log file
    setLogFile("wordtool.log");
}

Logger::~Logger() {
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::setLogFile(const std::string& filepath) {
    if (m_logFile.is_open()) {
        m_logFile.close();
    }
    m_logFile.open(filepath, std::ios::out | std::ios::app);
}

void Logger::setConsoleOutput(bool enabled) {
    m_consoleEnabled = enabled;
}

void Logger::setMinLevel(LogLevel level) {
    m_minLevel = level;
}

std::string Logger::levelToString(LogLevel level) {
    switch (level) {
        case LogLevel::DEBUG:   return "DEBUG";
        case LogLevel::INFO:    return "INFO";
        case LogLevel::WARNING: return "WARN";
        case LogLevel::ERROR:   return "ERROR";
    }
    return "UNKNOWN";
}

std::string Logger::getTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    struct tm buf = {};
    struct tm* timeinfo = std::localtime(&in_time_t);
    if (timeinfo) {
        buf = *timeinfo;
    }
    ss << std::put_time(&buf, "%Y-%m-%d %H:%M:%S");
    return ss.str();
}

void Logger::log(LogLevel level, const std::string& sender, const std::string& message) {
    if (static_cast<int>(level) < static_cast<int>(m_minLevel)) {
        return;
    }

    std::string timeStr = getTimestamp();
    std::string levelStr = levelToString(level);
    
    std::stringstream logMsg;
    logMsg << "[" << timeStr << "] [" << levelStr << "] [" << sender << "] " << message;
    
    std::string logStr = logMsg.str();

    if (m_logFile.is_open()) {
        m_logFile << logStr << std::endl;
    }

    if (m_consoleEnabled) {
        if (level == LogLevel::ERROR) {
            std::cerr << "\033[1;31m" << logStr << "\033[0m" << std::endl;
        } else if (level == LogLevel::WARNING) {
            std::cout << "\033[1;33m" << logStr << "\033[0m" << std::endl;
        } else if (level == LogLevel::DEBUG) {
            std::cout << "\033[1;30m" << logStr << "\033[0m" << std::endl;
        } else {
            std::cout << logStr << std::endl;
        }
    }
}

#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <iostream>

enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR
};

class Logger {
public:
    static Logger& getInstance();

    void setLogFile(const std::string& filepath);
    void setConsoleOutput(bool enabled);
    void setMinLevel(LogLevel level);

    void log(LogLevel level, const std::string& sender, const std::string& message);
    
    // Convenience wrappers
    void debug(const std::string& sender, const std::string& message) { log(LogLevel::DEBUG, sender, message); }
    void info(const std::string& sender, const std::string& message) { log(LogLevel::INFO, sender, message); }
    void warn(const std::string& sender, const std::string& message) { log(LogLevel::WARNING, sender, message); }
    void error(const std::string& sender, const std::string& message) { log(LogLevel::ERROR, sender, message); }

private:
    Logger();
    ~Logger();
    
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    std::string levelToString(LogLevel level);
    std::string getTimestamp();

    std::ofstream m_logFile;
    bool m_consoleEnabled;
    LogLevel m_minLevel;
};

#endif // LOGGER_H

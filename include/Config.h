#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <unordered_map>

class Config {
public:
    static Config& getInstance();

    bool load(const std::string& filepath);
    bool save(const std::string& filepath);

    std::string getString(const std::string& key, const std::string& defaultVal) const;
    int getInt(const std::string& key, int defaultVal) const;
    bool getBool(const std::string& key, bool defaultVal) const;

    void setString(const std::string& key, const std::string& value);
    void setInt(const std::string& key, int value);
    void setBool(const std::string& key, bool value);

private:
    Config();
    ~Config() = default;

    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    std::unordered_map<std::string, std::string> m_settings;
};

#endif // CONFIG_H

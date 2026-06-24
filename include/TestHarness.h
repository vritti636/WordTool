#ifndef TEST_HARNESS_H
#define TEST_HARNESS_H

#include <iostream>
#include <vector>
#include <string>
#include <functional>

struct TestCaseInfo {
    std::string name;
    std::function<void()> func;
};

class TestRegistry {
public:
    static TestRegistry& getInstance() {
        static TestRegistry instance;
        return instance;
    }

    void registerTestCase(const std::string& name, std::function<void()> func) {
        m_tests.push_back({name, func});
    }

    bool runAll() {
        std::cout << "\n=== Running WordTool Test Suite ===\n";
        size_t passed = 0;
        for (const auto& tc : m_tests) {
            std::cout << "[ RUN      ] " << tc.name << "\n";
            try {
                tc.func();
                std::cout << "\033[1;32m[  PASSED  ]\033[0m " << tc.name << "\n";
                passed++;
            } catch (const std::exception& e) {
                std::cout << "\033[1;31m[  FAILED  ]\033[0m " << tc.name << "\n";
                std::cout << "  Detail: " << e.what() << "\n";
            } catch (...) {
                std::cout << "\033[1;31m[  FAILED  ]\033[0m " << tc.name << "\n";
                std::cout << "  Detail: Unknown exception caught.\n";
            }
        }
        std::cout << "\n=== Test Results: " << passed << "/" << m_tests.size() << " passed ===\n";
        return passed == m_tests.size();
    }

private:
    std::vector<TestCaseInfo> m_tests;
    TestRegistry() = default;
};

// Macro for test cases
#define TEST_CASE(name) \
    static void name(); \
    static const bool name##_registered = []() { \
        TestRegistry::getInstance().registerTestCase(#name, name); \
        return true; \
    }(); \
    static void name()

// Assertions
#define ASSERT_TRUE(expr) \
    if (!(expr)) { \
        throw std::runtime_error("Assertion failed: " #expr " at " __FILE__ ":" + std::to_string(__LINE__)); \
    }

#define ASSERT_FALSE(expr) \
    if (expr) { \
        throw std::runtime_error("Assertion failed: !(" #expr ") at " __FILE__ ":" + std::to_string(__LINE__)); \
    }

#define ASSERT_EQ(a, b) \
    if ((a) != (b)) { \
        throw std::runtime_error("Assertion failed: " #a " == " #b " at " __FILE__ ":" + std::to_string(__LINE__) + \
                                 " (values: '" + std::to_string(a) + "' vs '" + std::to_string(b) + "')"); \
    }

#define ASSERT_STR_EQ(a, b) \
    if (std::string(a) != std::string(b)) { \
        throw std::runtime_error("Assertion failed: " #a " == " #b " at " __FILE__ ":" + std::to_string(__LINE__) + \
                                 " (values: '" + std::string(a) + "' vs '" + std::string(b) + "')"); \
    }

#endif // TEST_HARNESS_H

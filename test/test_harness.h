#ifndef ROBOFLEX_TEST_HARNESS_H
#define ROBOFLEX_TEST_HARNESS_H

#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace roboflex::test {

struct TestCase {
    std::string name;
    std::function<void()> fn;
};

inline std::vector<TestCase>& registry()
{
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> fn)
    {
        registry().push_back(TestCase{name, std::move(fn)});
    }
};

inline int run_all()
{
    int failures = 0;
    for (const auto& test : registry()) {
        try {
            test.fn();
            std::cout << "[PASS] " << test.name << "\n";
        } catch (const std::exception& e) {
            failures += 1;
            std::cerr << "[FAIL] " << test.name << ": " << e.what() << "\n";
        } catch (...) {
            failures += 1;
            std::cerr << "[FAIL] " << test.name << ": unknown exception\n";
        }
    }
    return failures;
}

} // namespace roboflex::test

#define ROBOFLEX_TEST(name)                                                     \
    static void name();                                                         \
    static ::roboflex::test::Registrar name##_registrar(#name, name);           \
    static void name()

#define ROBOFLEX_CHECK(cond)                                                    \
    do {                                                                        \
        if (!(cond)) {                                                          \
            std::ostringstream _roboflex_test_oss;                              \
            _roboflex_test_oss << "check failed: " #cond                        \
                               << " at " << __FILE__ << ":" << __LINE__;        \
            throw std::runtime_error(_roboflex_test_oss.str());                 \
        }                                                                       \
    } while (0)

#define ROBOFLEX_CHECK_EQ(actual, expected)                                     \
    do {                                                                        \
        const auto& _roboflex_actual = (actual);                                \
        const auto& _roboflex_expected = (expected);                            \
        if (!(_roboflex_actual == _roboflex_expected)) {                        \
            std::ostringstream _roboflex_test_oss;                              \
            _roboflex_test_oss << "check failed: " #actual " == " #expected     \
                               << " (" << _roboflex_actual                      \
                               << " != " << _roboflex_expected << ")"           \
                               << " at " << __FILE__ << ":" << __LINE__;        \
            throw std::runtime_error(_roboflex_test_oss.str());                 \
        }                                                                       \
    } while (0)

#endif // ROBOFLEX_TEST_HARNESS_H

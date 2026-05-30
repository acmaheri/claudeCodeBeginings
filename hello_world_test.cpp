#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <cassert>

// --- test harness ---

int tests_run = 0;
int tests_failed = 0;

#define TEST(name) void name()
#define RUN(name) do { \
    ++tests_run; \
    try { name(); std::cout << "  PASS  " #name "\n"; } \
    catch (const std::exception& e) { ++tests_failed; std::cout << "  FAIL  " #name ": " << e.what() << "\n"; } \
} while(0)

#define ASSERT_EQ(a, b) do { \
    if ((a) != (b)) throw std::runtime_error( \
        std::string("expected \"") + (b) + "\" got \"" + (a) + "\""); \
} while(0)

// --- unit under test ---

std::string greet();

// capture whatever greet() prints via cout when called through main's path
static std::string capture_greet() {
    std::ostringstream buf;
    std::streambuf* old = std::cout.rdbuf(buf.rdbuf());
    std::cout << greet() << std::endl;
    std::cout.rdbuf(old);
    return buf.str();
}

// --- tests ---

TEST(test_greet_returns_hello_world) {
    ASSERT_EQ(greet(), std::string("Hello, World!"));
}

TEST(test_greet_not_empty) {
    if (greet().empty()) throw std::runtime_error("greet() returned empty string");
}

TEST(test_greet_no_leading_whitespace) {
    std::string s = greet();
    if (!s.empty() && s.front() == ' ')
        throw std::runtime_error("output has unexpected leading whitespace");
}

TEST(test_greet_no_trailing_whitespace) {
    std::string s = greet();
    if (!s.empty() && s.back() == ' ')
        throw std::runtime_error("output has unexpected trailing whitespace");
}

TEST(test_cout_output_ends_with_newline) {
    std::string out = capture_greet();
    if (out.empty() || out.back() != '\n')
        throw std::runtime_error("printed output does not end with newline");
}

TEST(test_cout_output_content) {
    std::string out = capture_greet();
    // strip trailing newline before comparing
    if (!out.empty() && out.back() == '\n') out.pop_back();
    ASSERT_EQ(out, std::string("Hello, World!"));
}

// --- runner ---

int main() {
    std::cout << "Running hello_world tests...\n";
    RUN(test_greet_returns_hello_world);
    RUN(test_greet_not_empty);
    RUN(test_greet_no_leading_whitespace);
    RUN(test_greet_no_trailing_whitespace);
    RUN(test_cout_output_ends_with_newline);
    RUN(test_cout_output_content);
    std::cout << "\n" << (tests_run - tests_failed) << "/" << tests_run << " tests passed.\n";
    return tests_failed == 0 ? 0 : 1;
}

#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

// Mo rong tu tam (low, high) ra hai phia de thu thap cac chuoi doi xung.
void expandFromCenter(const std::string& s, int low, int high,
                      std::set<std::string>& palindromes) {
    int n = static_cast<int>(s.size());
    while (low >= 0 && high < n && s[low] == s[high]) {
        palindromes.insert(s.substr(static_cast<size_t>(low),
                                    static_cast<size_t>(high - low + 1)));
        --low;
        ++high;
    }
}

// Tim tat ca cac chuoi con doi xung phan biet trong s.
std::vector<std::string> findAllPalindromicSubstrings(const std::string& s) {
    std::set<std::string> palindromes;
    int n = static_cast<int>(s.size());

    for (int i = 0; i < n; ++i) {
        // Chuoi doi xung do dai le (tam la s[i])
        expandFromCenter(s, i, i, palindromes);
        // Chuoi doi xung do dai chan (tam nam giua s[i] va s[i + 1])
        expandFromCenter(s, i, i + 1, palindromes);
    }

    return std::vector<std::string>(palindromes.begin(), palindromes.end());
}

void printVector(const std::vector<std::string>& vec) {
    std::cout << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        std::cout << "\"" << vec[i] << "\"";
        if (i + 1 < vec.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

struct TestCase {
    std::string input;
    std::vector<std::string> expected;
};

int main() {
    std::vector<TestCase> tests = {
        {
            "google",
            {"e", "g", "goog", "l", "o", "oo"}
        },
        {
            "",
            {}
        },
        {
            "aaa",
            {"a", "aa", "aaa"}
        },
        {
            "ababa",
            {"a", "aba", "ababa", "b", "bab"}
        }
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        std::vector<std::string> output = findAllPalindromicSubstrings(tests[i].input);
        std::cout << "Test " << (i + 1)
                  << " | Input: \"" << tests[i].input << "\""
                  << " | Output: ";
        printVector(output);
        std::cout << " | Expected: ";
        printVector(tests[i].expected);
        std::cout << "\n";
        assert(output == tests[i].expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

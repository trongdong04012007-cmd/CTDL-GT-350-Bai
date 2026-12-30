#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Kiem tra hai chuoi s1 va s2 co phai la anagram cua nhau hay khong.
// Su dung mang dem tan suat 256 ky tu ASCII/byte.
bool isAnagram(const std::string& s1, const std::string& s2) {
    if (s1.size() != s2.size()) {
        return false;
    }

    int freq[256] = {0};

    // Tang tan suat cho s1 va giam tan suat cho s2 trong cung mot vong lap
    for (size_t i = 0; i < s1.size(); ++i) {
        ++freq[static_cast<unsigned char>(s1[i])];
        --freq[static_cast<unsigned char>(s2[i])];
    }

    // Neu tat ca phan tu trong bang tan suat deu bang 0 thi hai chuoi la anagram
    for (int i = 0; i < 256; ++i) {
        if (freq[i] != 0) {
            return false;
        }
    }

    return true;
}

struct TestCase {
    std::string s1;
    std::string s2;
    bool expected;
};

int main() {
    std::vector<TestCase> tests = {
        {"silent", "listen", true},
        {"", "", true},
        {"hello", "world", false},
        {"aab", "aba", true},
        {"aab", "abb", false}
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        bool output = isAnagram(tests[i].s1, tests[i].s2);
        std::cout << "Test " << (i + 1)
                  << " | Input: s1 = \"" << tests[i].s1 << "\", s2 = \"" << tests[i].s2 << "\""
                  << " | Output: " << (output ? "true" : "false")
                  << " | Expected: " << (tests[i].expected ? "true" : "false") << "\n";
        assert(output == tests[i].expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

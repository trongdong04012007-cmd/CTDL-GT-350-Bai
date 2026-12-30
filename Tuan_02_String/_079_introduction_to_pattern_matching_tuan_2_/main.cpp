#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Xay dung mang LPS (Longest Proper Prefix which is also Suffix) cho thuat toan KMP
std::vector<int> buildLPS(const std::string& pattern) {
    size_t m = pattern.size();
    std::vector<int> lps(m, 0);
    int len = 0;
    size_t i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            ++len;
            lps[i] = len;
            ++i;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                ++i;
            }
        }
    }
    return lps;
}

// Tim tat ca vi tri bat dau (0-indexed) cua pattern trong text bang thuat toan KMP
std::vector<int> kmpSearch(const std::string& text, const std::string& pattern) {
    std::vector<int> occurrences;
    if (pattern.empty() || pattern.size() > text.size()) {
        return occurrences;
    }

    std::vector<int> lps = buildLPS(pattern);
    size_t n = text.size();
    size_t m = pattern.size();
    size_t i = 0;
    size_t j = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            ++i;
            ++j;
        }

        if (j == m) {
            occurrences.push_back(static_cast<int>(i - j));
            j = static_cast<size_t>(lps[j - 1]);
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0) {
                j = static_cast<size_t>(lps[j - 1]);
            } else {
                ++i;
            }
        }
    }
    return occurrences;
}

void printIntVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban - nhieu lan xuat hien
    {
        std::string text = "ABABDABACDABABCABAB";
        std::string pattern = "ABABCABAB";
        std::vector<int> expected;
        expected.push_back(10);

        std::vector<int> out = kmpSearch(text, pattern);
        std::cout << "Test 1\nInput: text = \"" << text << "\", pattern = \"" << pattern
                  << "\"\nOutput: ";
        printIntVector(out);
        std::cout << "\nExpected: ";
        printIntVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Truong hop chong lap (overlapping occurrences)
    {
        std::string text = "AAAAA";
        std::string pattern = "AA";
        std::vector<int> expected;
        expected.push_back(0);
        expected.push_back(1);
        expected.push_back(2);
        expected.push_back(3);

        std::vector<int> out = kmpSearch(text, pattern);
        std::cout << "Test 2\nInput: text = \"" << text << "\", pattern = \"" << pattern
                  << "\"\nOutput: ";
        printIntVector(out);
        std::cout << "\nExpected: ";
        printIntVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien - pattern dai hon text hoac rong
    {
        std::string text = "ABC";
        std::string pattern1 = "ABCD";
        std::string pattern2 = "";
        std::vector<int> expected;

        std::vector<int> out1 = kmpSearch(text, pattern1);
        std::vector<int> out2 = kmpSearch(text, pattern2);
        std::cout << "Test 3\nInput: text = \"ABC\", pattern = \"ABCD\" and \"\"\nOutput: ";
        printIntVector(out1);
        std::cout << " and ";
        printIntVector(out2);
        std::cout << "\nExpected: [] and []\n\n";
        assert(out1 == expected);
        assert(out2 == expected);
    }

    // Test 4: Truong hop khong tim thay
    {
        std::string text = "HELLO WORLD";
        std::string pattern = "XYZ";
        std::vector<int> expected;

        std::vector<int> out = kmpSearch(text, pattern);
        std::cout << "Test 4\nInput: text = \"HELLO WORLD\", pattern = \"XYZ\"\nOutput: ";
        printIntVector(out);
        std::cout << "\nExpected: ";
        printIntVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
#include <iostream>
#include <set>
#include <string>
#include <vector>

// Ham de quy quay lui sinh tat ca cac chuoi dan xen cua s1 va s2.
// Su dung std::set de loai bo trung lap va sap xep theo thu tu tu dien.
void backtrackInterleave(const std::string& s1, size_t i,
                         const std::string& s2, size_t j,
                         std::string& current,
                         std::set<std::string>& uniqueResults) {
    // Khi da dung het ky tu cua ca hai chuoi, luu ket qua
    if (i == s1.size() && j == s2.size()) {
        uniqueResults.insert(current);
        return;
    }

    // Chon ky tu tiep theo tu s1 (neu con)
    if (i < s1.size()) {
        current.push_back(s1[i]);
        backtrackInterleave(s1, i + 1, s2, j, current, uniqueResults);
        current.pop_back();
    }

    // Chon ky tu tiep theo tu s2 (neu con)
    if (j < s2.size()) {
        current.push_back(s2[j]);
        backtrackInterleave(s1, i, s2, j + 1, current, uniqueResults);
        current.pop_back();
    }
}

std::vector<std::string> findAllInterleavings(const std::string& s1, const std::string& s2) {
    std::set<std::string> uniqueResults;
    std::string current;
    current.reserve(s1.size() + s2.size());

    backtrackInterleave(s1, 0, s2, 0, current, uniqueResults);
    return std::vector<std::string>(uniqueResults.begin(), uniqueResults.end());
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
    std::string s1;
    std::string s2;
    std::vector<std::string> expected;
};

int main() {
    std::vector<TestCase> tests = {
        {
            "AB", "CD",
            {"ABCD", "ACBD", "ACDB", "CABD", "CADB", "CDAB"}
        },
        {
            "", "XYZ",
            {"XYZ"}
        },
        {
            "AB", "AC",
            {"AABC", "AACB", "ABAC", "ACAB"}
        },
        {
            "A", "A",
            {"AA"}
        }
    };

    for (size_t i = 0; i < tests.size(); ++i) {
        std::vector<std::string> output = findAllInterleavings(tests[i].s1, tests[i].s2);
        std::cout << "Test " << (i + 1)
                  << " | Input: s1 = \"" << tests[i].s1 << "\", s2 = \"" << tests[i].s2 << "\""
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

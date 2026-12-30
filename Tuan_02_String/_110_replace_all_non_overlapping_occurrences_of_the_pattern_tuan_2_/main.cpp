#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Xay dung mang LPS (Longest Prefix Suffix) cho thuat toan KMP
std::vector<int> buildLPS(const std::string& pattern) {
    int m = (int)pattern.length();
    std::vector<int> lps((size_t)m, 0);
    int len = 0;
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            ++len;
            lps[i] = len;
            ++i;
        } else if (len != 0) {
            len = lps[len - 1];
        } else {
            lps[i] = 0;
            ++i;
        }
    }
    return lps;
}

// Thay the tat ca cac lan xuat hien khong chong cheo (non-overlapping) cua pattern
// trong chuoi str bang ky tu ch trong thoi gian tuyen tinh O(n + m) su dung KMP.
std::string replaceNonOverlapping(const std::string& str,
                                  const std::string& pattern,
                                  char ch) {
    int n = (int)str.length();
    int m = (int)pattern.length();
    if (m == 0 || n < m) {
        return str;
    }

    std::vector<int> lps = buildLPS(pattern);
    std::string result;
    result.reserve((size_t)n);

    int i = 0; // chi so tren str
    int j = 0; // chi so tren pattern

    while (i < n) {
        if (str[i] == pattern[j]) {
            ++i;
            ++j;
            if (j == m) {
                // Tim thay mot lan xuat hien day du: thay bang ch va reset j = 0
                // de dam bao lan tim tiep theo khong chong cheo len doan vua thay
                result.push_back(ch);
                j = 0;
            }
        } else if (j != 0) {
            // Day cac ky tu da khop mot phan truoc do vao ket qua va lui j theo LPS
            int nextJ = lps[j - 1];
            int flushCount = j - nextJ;
            for (int k = 0; k < flushCount; ++k) {
                result.push_back(pattern[k]);
            }
            j = nextJ;
        } else {
            result.push_back(str[i]);
            ++i;
        }
    }

    // Neu cuoi chuoi con phan khop do dang, ghi not vao ket qua
    for (int k = 0; k < j; ++k) {
        result.push_back(pattern[k]);
    }

    return result;
}

void runTest(int testId,
             const std::string& str,
             const std::string& pattern,
             char ch,
             const std::string& expected) {
    std::string output = replaceNonOverlapping(str, pattern, ch);
    std::cout << "Test " << testId
              << " | Input: (\"" << str << "\", \"" << pattern << "\", '" << ch << "')"
              << " | Output: \"" << output << "\""
              << " | Expected: \"" << expected << "\""
              << std::endl;
    assert(output == expected);
}

int main() {
    runTest(1, "ABCABCXABC", "ABC", '@', "@@X@");
    runTest(2, "AAAA", "AA", 'X', "XX");
    runTest(3, "ABABA", "ABA", 'X', "XBA");
    runTest(4, "HELLO", "WORLD", '*', "HELLO");
    runTest(5, "ABC", "", '#', "ABC");

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

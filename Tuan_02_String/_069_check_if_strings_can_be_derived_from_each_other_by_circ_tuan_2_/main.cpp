#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Xay dung mang LPS (Longest Proper Prefix which is also Suffix) cho thuat toan KMP
std::vector<int> buildLPS(const std::string& pattern) {
    int m = static_cast<int>(pattern.size());
    std::vector<int> lps(m, 0);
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

// Tim kiem chuoi con bang KMP trong thoi gian O(n + m)
bool kmpSearch(const std::string& text, const std::string& pattern) {
    if (pattern.empty()) {
        return true;
    }
    std::vector<int> lps = buildLPS(pattern);
    int n = static_cast<int>(text.size());
    int m = static_cast<int>(pattern.size());
    int i = 0;
    int j = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            ++i;
            ++j;
            if (j == m) {
                return true;
            }
        } else if (j != 0) {
            j = lps[j - 1];
        } else {
            ++i;
        }
    }
    return false;
}

// Kiem tra hai chuoi s1 va s2 co the xoay vong thanh nhau hay khong
bool areCircularRotations(const std::string& s1, const std::string& s2) {
    if (s1.size() != s2.size()) {
        return false;
    }
    if (s1.empty()) {
        return true;
    }
    // s2 la phep xoay cua s1 khi va chi khi s2 la chuoi con cua (s1 + s1)
    std::string doubled = s1 + s1;
    return kmpSearch(doubled, s2);
}

int main() {
    // Test 1: Co ban - "X" va "Y" la phep xoay vong cua nhau ("ABACD" -> "CDABA")
    {
        std::string s1 = "ABACD";
        std::string s2 = "CDABA";
        bool result = areCircularRotations(s1, s2);
        bool expected = true;
        std::cout << "Test 1 - Input: \"" << s1 << "\", \"" << s2 << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 2: Cung ky tu nhung thu tu khong phai phep xoay ("ABACD" vs "ACBDA")
    {
        std::string s1 = "ABACD";
        std::string s2 = "ACBDA";
        bool result = areCircularRotations(s1, s2);
        bool expected = false;
        std::cout << "Test 2 - Input: \"" << s1 << "\", \"" << s2 << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 3: Truong hop bien - do dai khac nhau va chuoi rong
    {
        bool resDiffLen = areCircularRotations("ABC", "ABCD");
        bool resBothEmpty = areCircularRotations("", "");
        bool resSingle = areCircularRotations("a", "a");
        std::cout << "Test 3 - Input: (\"ABC\",\"ABCD\"), (\"\",\"\"), (\"a\",\"a\")\n";
        std::cout << "  Output: " << (resDiffLen ? "true" : "false") << ", "
                  << (resBothEmpty ? "true" : "false") << ", "
                  << (resSingle ? "true" : "false")
                  << " | Expected: false, true, true\n";
        assert(resDiffLen == false);
        assert(resBothEmpty == true);
        assert(resSingle == true);
    }

    // Test 4: Truong hop dac biet - chuoi co ky tu lap lai ("aaba" va "baaa")
    {
        std::string s1 = "aaba";
        std::string s2 = "baaa";
        bool result = areCircularRotations(s1, s2);
        bool expected = true;
        std::cout << "Test 4 - Input: \"" << s1 << "\", \"" << s2 << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

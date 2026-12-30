#include <cassert>
#include <iostream>
#include <string>

// Mo rong doi xung tu tam [left, right] va tra ve do dai palindrome tim duoc
void expandAroundCenter(const std::string& s, int left, int right,
                        int& bestStart, int& bestLen) {
    int n = static_cast<int>(s.size());
    while (left >= 0 && right < n && s[left] == s[right]) {
        int currentLen = right - left + 1;
        if (currentLen > bestLen) {
            bestLen = currentLen;
            bestStart = left;
        }
        --left;
        ++right;
    }
}

// Tim chuoi con doi xung dai nhat khong dung DP voi khong gian phu O(1)
std::string longestPalindromicSubstring(const std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return s;
    }

    int bestStart = 0;
    int bestLen = 1;

    for (int i = 0; i < n; ++i) {
        // Truong hop do dai le: tam la 1 ky tu tai i
        expandAroundCenter(s, i, i, bestStart, bestLen);
        // Truong hop do dai chan: tam nam giua i va i + 1
        expandAroundCenter(s, i, i + 1, bestStart, bestLen);
    }

    return s.substr(bestStart, bestLen);
}

int main() {
    // Test 1: Chuoi co ban co palindrome o giua ("bananas" -> "anana")
    {
        std::string s = "bananas";
        std::string result = longestPalindromicSubstring(s);
        std::string expected = "anana";
        std::cout << "Test 1 - Input: \"" << s << "\"\n";
        std::cout << "  Output: \"" << result << "\", Expected: \"" << expected << "\"\n";
        assert(result == expected);
    }

    // Test 2: Chuoi co palindrome do dai chan ("forgeeksskeegfor" -> "geeksskeeg")
    {
        std::string s = "forgeeksskeegfor";
        std::string result = longestPalindromicSubstring(s);
        std::string expected = "geeksskeeg";
        std::cout << "Test 2 - Input: \"" << s << "\"\n";
        std::cout << "  Output: \"" << result << "\", Expected: \"" << expected << "\"\n";
        assert(result == expected);
    }

    // Test 3: Truong hop bien - chuoi rong va chuoi 1 ky tu
    {
        std::string sEmpty = "";
        std::string sSingle = "x";
        std::string resEmpty = longestPalindromicSubstring(sEmpty);
        std::string resSingle = longestPalindromicSubstring(sSingle);
        std::cout << "Test 3 - Input: \"\" and \"x\"\n";
        std::cout << "  Output: \"" << resEmpty << "\", \"" << resSingle
                  << "\" | Expected: \"\", \"x\"\n";
        assert(resEmpty == "");
        assert(resSingle == "x");
    }

    // Test 4: Truong hop dac biet - khong co ky tu nao trung lap ("abcdef")
    {
        std::string s = "abcdef";
        std::string result = longestPalindromicSubstring(s);
        std::cout << "Test 4 - Input: \"" << s << "\"\n";
        std::cout << "  Output: \"" << result << "\", Expected length: 1\n";
        assert(result.size() == 1);
        assert(result == "a");
    }

    // Test 5: Toan bo chuoi giong nhau ("aaaa")
    {
        std::string s = "aaaa";
        std::string result = longestPalindromicSubstring(s);
        std::string expected = "aaaa";
        std::cout << "Test 5 - Input: \"" << s << "\"\n";
        std::cout << "  Output: \"" << result << "\", Expected: \"" << expected << "\"\n";
        assert(result == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

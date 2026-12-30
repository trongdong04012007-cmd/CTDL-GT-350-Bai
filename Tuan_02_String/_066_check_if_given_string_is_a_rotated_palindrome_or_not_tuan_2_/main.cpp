#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Kiem tra chuoi s co phai la mot phep xoay vong cua mot chuoi doi xung hay khong
// Su dung thuat toan Manacher tren chuoi nhan doi (s + s) trong O(n)
bool isRotatedPalindrome(const std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return true;
    }

    // Moi phep xoay vong cua s deu la mot chuoi con do dai n trong (s + s)
    std::string doubled = s + s;
    int m = static_cast<int>(doubled.size());

    // Bien doi chuoi de xu ly thong nhat ca do dai chan va le: "^#a#b#...#$"
    std::string t;
    t.reserve(2 * m + 3);
    t.push_back('^');
    for (int i = 0; i < m; ++i) {
        t.push_back('#');
        t.push_back(doubled[i]);
    }
    t.push_back('#');
    t.push_back('$');

    int tLen = static_cast<int>(t.size());
    std::vector<int> p(tLen, 0);
    int center = 0;
    int right = 0;

    for (int i = 1; i < tLen - 1; ++i) {
        int mirror = 2 * center - i;
        if (i < right) {
            p[i] = std::min(right - i, p[mirror]);
        }

        // Mo rong doi xung quanh tam i (co kiem tra bien an toan voi moi ky tu)
        while (i - p[i] - 1 >= 0 && i + p[i] + 1 < tLen &&
               t[i + p[i] + 1] == t[i - p[i] - 1]) {
            ++p[i];
        }

        if (i + p[i] > right) {
            center = i;
            right = i + p[i];
        }

        // p[i] chinh la do dai palindrome goc trong doubled quanh tam i.
        // Chuoi doi xung do dai >= n va cung tinh chan le voi n co the thu gon ve do dai n.
        if (p[i] >= n && (p[i] % 2 == n % 2)) {
            return true;
        }
    }

    return false;
}

int main() {
    // Test 1: Chuoi co ban la phep xoay cua palindrome ("CBAABCD" -> "ABCDCBA")
    {
        std::string s = "CBAABCD";
        bool result = isRotatedPalindrome(s);
        bool expected = true;
        std::cout << "Test 1 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 2: Chuoi khong phai phep xoay cua palindrome ("BAABCA" co do dai chan 6 nhung 'C' chi xuat hien 1 lan)
    {
        std::string s = "BAABCA";
        bool result = isRotatedPalindrome(s);
        bool expected = false;
        std::cout << "Test 2 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 3: Truong hop bien - chuoi rong "" va chuoi 1 ky tu "z"
    {
        std::string sEmpty = "";
        std::string sSingle = "z";
        bool resEmpty = isRotatedPalindrome(sEmpty);
        bool resSingle = isRotatedPalindrome(sSingle);
        std::cout << "Test 3 - Input: \"\" and \"z\"\n";
        std::cout << "  Output: " << (resEmpty ? "true" : "false")
                  << ", " << (resSingle ? "true" : "false")
                  << " | Expected: true, true\n";
        assert(resEmpty == true);
        assert(resSingle == true);
    }

    // Test 4: Truong hop dac biet - chuoi do dai chan co phep xoay chan ("ab" khong doi xung,
    // tranh nham voi "aba" do dai 3 xuat hien trong "abab")
    {
        std::string s = "ab";
        bool result = isRotatedPalindrome(s);
        bool expected = false;
        std::cout << "Test 4 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    // Test 5: Chuoi do dai chan la phep xoay palindrome ("aaabba" xoay phai 2 -> "baaaab")
    {
        std::string s = "aaabba";
        bool result = isRotatedPalindrome(s);
        bool expected = true;
        std::cout << "Test 5 - Input: \"" << s << "\"\n";
        std::cout << "  Output: " << (result ? "true" : "false")
                  << ", Expected: " << (expected ? "true" : "false") << "\n";
        assert(result == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

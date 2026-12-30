#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

// Xay dung palindrome dai nhat co the bang cach hoan vi hoac xoa ky tu tu chuoi s.
// Uu tien chon ky tu theo thu tu ma ASCII tang dan de ket qua xac dinh (deterministic).
std::string longestPalindrome(const std::string& s) {
    int freq[256] = {0};
    for (int i = 0; i < (int)s.length(); ++i) {
        ++freq[(unsigned char)s[i]];
    }

    std::string left;
    bool hasMid = false;
    char mid = '\0';

    // Moi cap ky tu giong nhau duoc chia deu vao nua trai va nua phai.
    // Neu co it nhat mot ky tu xuat hien le lan, chon 1 ky tu dat o chinh giua.
    for (int code = 0; code < 256; ++code) {
        int pairs = freq[code] / 2;
        if (pairs > 0) {
            left.append((size_t)pairs, (char)code);
        }
        if (freq[code] % 2 == 1 && !hasMid) {
            hasMid = true;
            mid = (char)code;
        }
    }

    std::string right = left;
    std::reverse(right.begin(), right.end());

    if (hasMid) {
        return left + std::string(1, mid) + right;
    }
    return left + right;
}

bool isPalindrome(const std::string& s) {
    int l = 0;
    int r = (int)s.length() - 1;
    while (l < r) {
        if (s[l] != s[r]) {
            return false;
        }
        ++l;
        --r;
    }
    return true;
}

void runTest(int testId,
             const std::string& input,
             const std::string& expected,
             int expectedLen) {
    std::string output = longestPalindrome(input);
    std::cout << "Test " << testId
              << " | Input: \"" << input << "\""
              << " | Output: \"" << output << "\" (len=" << output.length() << ")"
              << " | Expected: \"" << expected << "\" (len=" << expectedLen << ")"
              << std::endl;
    assert(isPalindrome(output));
    assert((int)output.length() == expectedLen);
    assert(output == expected);
}

int main() {
    runTest(1, "ABBDAB", "ABBBA", 5);
    runTest(2, "abccccdd", "ccdadcc", 7);
    runTest(3, "aabbcc", "abccba", 6);
    runTest(4, "abcde", "a", 1);
    runTest(5, "", "", 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

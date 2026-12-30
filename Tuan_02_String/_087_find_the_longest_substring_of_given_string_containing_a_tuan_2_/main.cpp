#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Tim chuoi con dai nhat chua toan bo cac ky tu phan biet (khong lap ky tu)
std::string longestSubstringAllDistinct(const std::string& s) {
    if (s.empty()) {
        return "";
    }

    int n = static_cast<int>(s.size());
    // Luu vi tri xuat hien gan nhat cua moi ky tu ASCII
    std::vector<int> lastSeen(256, -1);

    int left = 0;
    int bestStart = 0;
    int bestLen = 0;

    for (int right = 0; right < n; ++right) {
        unsigned char ch = static_cast<unsigned char>(s[right]);
        // Neu ky tu da xuat hien ben trong cua so hien tai, day left qua vi tri do
        if (lastSeen[ch] >= left) {
            left = lastSeen[ch] + 1;
        }
        lastSeen[ch] = right;

        int currentLen = right - left + 1;
        if (currentLen > bestLen) {
            bestLen = currentLen;
            bestStart = left;
        }
    }

    return s.substr(static_cast<std::size_t>(bestStart),
                    static_cast<std::size_t>(bestLen));
}

int main() {
    // Test 1: Chuoi co ban co nhieu ky tu lap xen ke
    {
        std::string input = "abbcdafeegh";
        std::string expected = "bcdafe";
        std::string output = longestSubstringAllDistinct(input);

        std::cout << "Test 1\n";
        std::cout << "Input: \"" << input << "\"\n";
        std::cout << "Output: \"" << output << "\"\n";
        std::cout << "Expected: \"" << expected << "\"\n\n";

        assert(output == expected);
    }

    // Test 2: Truong hop bien: chuoi rong va chuoi chi gom 1 ky tu lap lai
    {
        std::string outEmpty = longestSubstringAllDistinct("");
        std::string outSame = longestSubstringAllDistinct("aaaaa");

        std::cout << "Test 2\n";
        std::cout << "Input: \"\" and \"aaaaa\"\n";
        std::cout << "Output: \"" << outEmpty << "\" and \"" << outSame << "\"\n";
        std::cout << "Expected: \"\" and \"a\"\n\n";

        assert(outEmpty == "");
        assert(outSame == "a");
    }

    // Test 3: Tat ca ky tu trong chuoi da phan biet hoan toan
    {
        std::string input = "findlongestsubstring";
        std::string expected = "ubstring"; // 'f','i','n','d','l','o','n' lap 'n' (findlo), ..., 'ubstring' dai 8?
        // Kiem tra thu cong "findlongestsubstring":
        // "findlo" (6), "ngest" (5? 'e','s','t','s'->'ngest' dai 5), "ubstring" (u,b,s,t,r,i,n,g -> 8 ky tu phan biet!)
        // Xem them "dlongest": d,l,o,n,g,e,s,t -> 8 ky tu phan biet! Vi tri som hon la "dlongest"!
        expected = "dlongest";
        std::string output = longestSubstringAllDistinct(input);

        std::cout << "Test 3\n";
        std::cout << "Input: \"" << input << "\"\n";
        std::cout << "Output: \"" << output << "\"\n";
        std::cout << "Expected: \"" << expected << "\"\n\n";

        assert(output == expected);
    }

    // Test 4: Chuoi tat ca ky tu khac nhau
    {
        std::string input = "abcdef";
        std::string expected = "abcdef";
        std::string output = longestSubstringAllDistinct(input);

        std::cout << "Test 4\n";
        std::cout << "Input: \"" << input << "\"\n";
        std::cout << "Output: \"" << output << "\"\n";
        std::cout << "Expected: \"" << expected << "\"\n\n";

        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
#include <iostream>
#include <string>
#include <unordered_map>

// Tim chuoi con dai nhat chua toi da k ky tu phan biet (k distinct characters)
std::string longestSubstringKDistinct(const std::string& s, int k) {
    if (s.empty() || k <= 0) {
        return "";
    }

    int n = static_cast<int>(s.size());
    std::unordered_map<char, int> freq;

    int bestStart = 0;
    int bestLen = 0;
    int left = 0;

    // Su dung cua so truot (Sliding Window) mo rong con tro right
    for (int right = 0; right < n; ++right) {
        ++freq[s[right]];

        // Thu hep cua so tu ben trai neu so ky tu phan biet vuot qua k
        while (static_cast<int>(freq.size()) > k) {
            char leftChar = s[left];
            --freq[leftChar];
            if (freq[leftChar] == 0) {
                freq.erase(leftChar);
            }
            ++left;
        }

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
    // Test 1: Truong hop co ban voi k = 2 va k = 3
    {
        std::string s = "abcbdbdbbdcdabd";
        std::string out2 = longestSubstringKDistinct(s, 2);
        std::string out3 = longestSubstringKDistinct(s, 3);
        std::string exp2 = "bdbdbbd";
        std::string exp3 = "bcbdbdbbdcd";

        std::cout << "Test 1\n";
        std::cout << "Input: s = \"" << s << "\", k = 2 and k = 3\n";
        std::cout << "Output: \"" << out2 << "\" and \"" << out3 << "\"\n";
        std::cout << "Expected: \"" << exp2 << "\" and \"" << exp3 << "\"\n\n";

        assert(out2 == exp2);
        assert(out3 == exp3);
    }

    // Test 2: Truong hop bien k = 0, chuoi rong, hoac k lon hon tong so ky tu phan biet
    {
        std::string outZero = longestSubstringKDistinct("abcdef", 0);
        std::string outEmpty = longestSubstringKDistinct("", 2);
        std::string outLargeK = longestSubstringKDistinct("abcbdbdbbdcdabd", 10);

        std::cout << "Test 2\n";
        std::cout << "Input: (\"abcdef\", 0), (\"\", 2), (\"abcbdbdbbdcdabd\", 10)\n";
        std::cout << "Output: \"" << outZero << "\", \"" << outEmpty << "\", \"" << outLargeK << "\"\n";
        std::cout << "Expected: \"\", \"\", \"abcbdbdbbdcdabd\"\n\n";

        assert(outZero == "");
        assert(outEmpty == "");
        assert(outLargeK == "abcbdbdbbdcdabd");
    }

    // Test 3: k = 1 va chuoi co cac doan ky tu trung lap
    {
        std::string s = "aaabbccccdd";
        std::string out = longestSubstringKDistinct(s, 1);
        std::string expected = "cccc";

        std::cout << "Test 3\n";
        std::cout << "Input: s = \"" << s << "\", k = 1\n";
        std::cout << "Output: \"" << out << "\"\n";
        std::cout << "Expected: \"" << expected << "\"\n\n";

        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

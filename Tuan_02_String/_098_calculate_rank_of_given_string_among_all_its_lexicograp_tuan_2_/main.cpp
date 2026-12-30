#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Tinh thu hang tu dien (1-based) cua chuoi s trong tat ca cac hoan vi phan biet
// da sap xep tang dan (ho tro ca chuoi co ky tu trung lap, do dai n <= 20)
unsigned long long calculateLexRank(const std::string& s) {
    size_t n = s.size();
    if (n == 0) {
        return 0;
    }

    // Tinh truoc giai thua tu 0! den n!
    std::vector<unsigned long long> fact(n + 1, 1);
    for (size_t i = 1; i <= n; ++i) {
        fact[i] = fact[i - 1] * static_cast<unsigned long long>(i);
    }

    // Dem tan suat xuat hien cua tung ky tu (256 ma ASCII)
    int freq[256] = {0};
    for (size_t i = 0; i < n; ++i) {
        freq[static_cast<unsigned char>(s[i])]++;
    }

    unsigned long long rank = 0;
    for (size_t i = 0; i < n; ++i) {
        unsigned char curr = static_cast<unsigned char>(s[i]);

        // Voi moi ky tu c nho hon curr va van con trong freq,
        // dem so hoan vi co the tao thanh khi dat c tai vi tri i
        for (int c = 0; c < static_cast<int>(curr); ++c) {
            if (freq[c] > 0) {
                freq[c]--;
                unsigned long long denom = 1;
                for (int k = 0; k < 256; ++k) {
                    if (freq[k] > 1) {
                        denom *= fact[static_cast<size_t>(freq[k])];
                    }
                }
                rank += fact[n - 1 - i] / denom;
                freq[c]++;
            }
        }

        // Co dinh ky tu s[i] tai vi tri i va giam tan suat
        freq[curr]--;
    }

    return rank + 1;
}

int main() {
    // Test 1: Chuoi cac ky tu phan biet ("DCBA" -> hoan vi cuoi cung = 24)
    {
        std::string s = "DCBA";
        unsigned long long out = calculateLexRank(s);
        unsigned long long expected = 24;

        std::cout << "Test 1\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    // Test 2: Chuoi "ACB" (ABC=1, ACB=2, BAC=3, BCA=4, CAB=5, CBA=6)
    {
        std::string s = "ACB";
        unsigned long long out = calculateLexRank(s);
        unsigned long long expected = 2;

        std::cout << "Test 2\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    // Test 3: Chuoi co ky tu trung lap ("BAA": AAB=1, ABA=2, BAA=3)
    {
        std::string s = "BAA";
        unsigned long long out = calculateLexRank(s);
        unsigned long long expected = 3;

        std::cout << "Test 3\nInput: \"" << s << "\"\nOutput: " << out
                  << "\nExpected: " << expected << "\n\n";
        assert(out == expected);
    }

    // Test 4: Truong hop bien chuoi 1 ky tu va chuoi rong
    {
        std::string s1 = "Z";
        std::string s2 = "";
        unsigned long long o1 = calculateLexRank(s1);
        unsigned long long o2 = calculateLexRank(s2);

        std::cout << "Test 4\nInput: \"" << s1 << "\", \"" << s2 << "\"\nOutput: "
                  << o1 << ", " << o2 << "\nExpected: 1, 0\n\n";
        assert(o1 == 1 && o2 == 0);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

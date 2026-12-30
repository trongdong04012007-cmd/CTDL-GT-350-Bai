#include <cassert>
#include <iostream>
#include <string>

// Xoa tai cho (in-place) tat ca chuoi con "AB" va ky tu 'C' khoi chuoi s
// Xu ly ca cac "AB" moi duoc tao ra sau khi xoa 'C' hoac 'AB' truoc do
void removeABandC(std::string& s) {
    size_t writeIdx = 0;

    for (size_t readIdx = 0; readIdx < s.size(); ++readIdx) {
        char ch = s[readIdx];
        if (ch == 'C') {
            // Bo qua ky tu 'C'
            continue;
        }
        if (ch == 'B' && writeIdx > 0 && s[writeIdx - 1] == 'A') {
            // Gap 'B' ma ky tu dung ngay truoc trong ket qua la 'A' -> xoa cap "AB"
            --writeIdx;
        } else {
            s[writeIdx++] = ch;
        }
    }

    s.resize(writeIdx);
}

int main() {
    // Test 1: Truong hop co ban co xoa day chuyen (ACCB -> AB -> "")
    {
        std::string s = "CBAABCAB";
        std::string inputCopy = s;
        removeABandC(s);
        std::string expected = "BA";
        std::cout << "Test 1\nInput: \"" << inputCopy << "\"\nOutput: \"" << s
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(s == expected);
    }

    // Test 2: Truong hop xoa het toan bo chuoi do tao ra "AB" long nhau
    {
        std::string s = "AABBCCAB";
        std::string inputCopy = s;
        removeABandC(s);
        std::string expected = "";
        std::cout << "Test 2\nInput: \"" << inputCopy << "\"\nOutput: \"" << s
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(s == expected);
    }

    // Test 3: Truong hop bien - chuoi rong va chuoi 1 ky tu
    {
        std::string s1 = "";
        std::string s2 = "C";
        std::string s3 = "A";
        removeABandC(s1);
        removeABandC(s2);
        removeABandC(s3);
        std::cout << "Test 3\nInput: \"\", \"C\", \"A\"\nOutput: \"" << s1 << "\", \"" << s2
                  << "\", \"" << s3 << "\"\nExpected: \"\", \"\", \"A\"\n\n";
        assert(s1 == "");
        assert(s2 == "");
        assert(s3 == "A");
    }

    // Test 4: Truong hop dac biet - khong co "AB", chi xoa 'C' ("BA" giu nguyen)
    {
        std::string s = "CBBAA";
        std::string inputCopy = s;
        removeABandC(s);
        std::string expected = "BBAA";
        std::cout << "Test 4\nInput: \"" << inputCopy << "\"\nOutput: \"" << s
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(s == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

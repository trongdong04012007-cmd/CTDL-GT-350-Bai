#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Xay dung mang LPS (Longest Proper Prefix which is also Suffix) cho mau pat
std::vector<int> computeLPS(const std::string& pat) {
    int m = static_cast<int>(pat.size());
    std::vector<int> lps(m, 0);
    int len = 0; // Do dai tien to-hau to dai nhat truoc do
    int i = 1;

    while (i < m) {
        if (pat[i] == pat[len]) {
            ++len;
            lps[i] = len;
            ++i;
        } else {
            if (len != 0) {
                // Lui ve do dai LPS truoc do ma khong tang i
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                ++i;
            }
        }
    }
    return lps;
}

// Tim tat ca cac vi tri bat dau (0-based) ma mau pat xuat hien trong chuoi txt bang KMP
std::vector<int> kmpSearch(const std::string& txt, const std::string& pat) {
    std::vector<int> matches;
    int n = static_cast<int>(txt.size());
    int m = static_cast<int>(pat.size());

    if (m == 0 || n < m) {
        return matches;
    }

    std::vector<int> lps = computeLPS(pat);
    int i = 0; // Chi so tren txt
    int j = 0; // Chi so tren pat

    while (i < n) {
        if (pat[j] == txt[i]) {
            ++i;
            ++j;
        }

        if (j == m) {
            // Tim thay mot lan xuat hien tai vi tri (i - j)
            matches.push_back(i - j);
            // Tiep tuc tim cac vi tri trung lap (overlapping) nho mang LPS
            j = lps[j - 1];
        } else if (i < n && pat[j] != txt[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                ++i;
            }
        }
    }
    return matches;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban va trung lap (overlapping matches)
    {
        std::string txt1 = "ABABDABACDABABCABAB";
        std::string pat1 = "ABABCABAB";
        std::vector<int> out1 = kmpSearch(txt1, pat1);
        std::vector<int> expected1(1, 10);

        std::string txtOverlap = "AAAAA";
        std::string patOverlap = "AA";
        std::vector<int> outOverlap = kmpSearch(txtOverlap, patOverlap);
        std::vector<int> expectedOverlap;
        expectedOverlap.push_back(0);
        expectedOverlap.push_back(1);
        expectedOverlap.push_back(2);
        expectedOverlap.push_back(3);

        std::cout << "Test 1 | Input: (\"ABABDABACDABABCABAB\", \"ABABCABAB\") & (\"AAAAA\", \"AA\")\n";
        std::cout << "Output: ";
        printVector(out1);
        std::cout << " & ";
        printVector(outOverlap);
        std::cout << "\nExpected: [10] & [0, 1, 2, 3]\n\n";

        assert(out1 == expected1);
        assert(outOverlap == expectedOverlap);
    }

    // Test 2: Truong hop bien - khong khop, mau dai hon van ban, chuoi rong
    {
        std::vector<int> noMatch = kmpSearch("ABCDEF", "XYZ");
        std::vector<int> patLonger = kmpSearch("AB", "ABC");
        std::vector<int> emptyPat = kmpSearch("ABC", "");
        std::vector<int> emptyTxt = kmpSearch("", "A");

        std::cout << "Test 2 | Input: (\"ABCDEF\",\"XYZ\"), (\"AB\",\"ABC\"), (\"ABC\",\"\"), (\"\",\"A\")\n";
        std::cout << "Output sizes: " << noMatch.size() << ", " << patLonger.size()
                  << ", " << emptyPat.size() << ", " << emptyTxt.size() << "\n";
        std::cout << "Expected sizes: 0, 0, 0, 0\n\n";

        assert(noMatch.empty());
        assert(patLonger.empty());
        assert(emptyPat.empty());
        assert(emptyTxt.empty());
    }

    // Test 3: Truong hop dac biet - nhieu lan xuat hien voi tien to-hau to lap lai
    {
        std::string txt3 = "aabaacaadaabaaba";
        std::string pat3 = "aaba";
        std::vector<int> out3 = kmpSearch(txt3, pat3);
        std::vector<int> expected3;
        expected3.push_back(0);
        expected3.push_back(9);
        expected3.push_back(12);

        std::vector<int> lps3 = computeLPS("ABABCABAB");
        std::vector<int> expectedLps;
        int lpsVals[] = {0, 0, 1, 2, 0, 1, 2, 3, 4};
        expectedLps.assign(lpsVals, lpsVals + 9);

        std::cout << "Test 3 | Input: txt=\"aabaacaadaabaaba\", pat=\"aaba\"\n";
        std::cout << "Output: ";
        printVector(out3);
        std::cout << "\nExpected: [0, 9, 12]\n\n";

        assert(out3 == expected3);
        assert(lps3 == expectedLps);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Tu cai dat thuat toan next_permutation cho chuoi ky tu theo thu tu tu dien
bool myNextPermutation(std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return false;
    }

    // Buoc 1: Tim chi so i lon nhat sao cho s[i] < s[i + 1] (pivot)
    int i = n - 2;
    while (i >= 0 && s[i] >= s[i + 1]) {
        --i;
    }

    // Neu khong tim thay pivot, chuoi dang o hoan vi lon nhat -> dao nguoc ve nho nhat
    if (i < 0) {
        std::reverse(s.begin(), s.end());
        return false;
    }

    // Buoc 2: Tim chi so j lon nhat (j > i) sao cho s[j] > s[i]
    int j = n - 1;
    while (s[j] <= s[i]) {
        --j;
    }

    // Buoc 3: Hoan doi s[i] va s[j]
    std::swap(s[i], s[j]);

    // Buoc 4: Dao nguoc doan hau to tu i + 1 den cuoi de thu duoc hau to nho nhat
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Sinh tat ca cac hoan vi duy nhat theo thu tu tu dien
std::vector<std::string> generateAllNextPermutations(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }
    std::sort(s.begin(), s.end());
    do {
        result.push_back(s);
    } while (myNextPermutation(s));
    return result;
}

int main() {
    // Test 1: Truong hop co ban - sinh tat ca hoan vi cua "abc" va kiem tra 1 buoc "abdc"
    {
        std::string s1 = "abc";
        std::vector<std::string> out1 = generateAllNextPermutations(s1);
        std::vector<std::string> expected1;
        expected1.push_back("abc");
        expected1.push_back("acb");
        expected1.push_back("bac");
        expected1.push_back("bca");
        expected1.push_back("cab");
        expected1.push_back("cba");

        std::string step = "abdc";
        bool hasNext = myNextPermutation(step);

        std::cout << "Test 1 | Input: \"abc\" (all) & \"abdc\" (1 step)\n";
        std::cout << "Output count: " << out1.size() << ", step(\"abdc\"): \"" << step << "\"\n";
        std::cout << "Expected count: 6, step(\"abdc\"): \"acbd\"\n\n";

        assert(out1 == expected1);
        assert(hasNext && step == "acbd");
    }

    // Test 2: Truong hop bien - chuoi da lon nhat ("cba"), 1 ky tu ("a"), chuoi rong ("")
    {
        std::string sMax = "cba";
        bool hasNextMax = myNextPermutation(sMax);

        std::string sOne = "a";
        bool hasNextOne = myNextPermutation(sOne);

        std::string sEmpty = "";
        bool hasNextEmpty = myNextPermutation(sEmpty);

        std::cout << "Test 2 | Input: \"cba\", \"a\", \"\"\n";
        std::cout << "Output: hasNext(\"cba\")=" << hasNextMax << " -> \"" << sMax
                  << "\", hasNext(\"a\")=" << hasNextOne << " -> \"" << sOne
                  << "\", hasNext(\"\")=" << hasNextEmpty << " -> \"" << sEmpty << "\"\n";
        std::cout << "Expected: false -> \"abc\", false -> \"a\", false -> \"\"\n\n";

        assert(!hasNextMax && sMax == "abc");
        assert(!hasNextOne && sOne == "a");
        assert(!hasNextEmpty && sEmpty == "");
    }

    // Test 3: Truong hop dac biet - ky tu trung lap ("aab") va doi chieu voi std::next_permutation
    {
        std::string sDup = "aab";
        std::vector<std::string> outDup = generateAllNextPermutations(sDup);
        std::vector<std::string> expectedDup;
        expectedDup.push_back("aab");
        expectedDup.push_back("aba");
        expectedDup.push_back("baa");

        // Doi chieu tung buoc giua myNextPermutation va std::next_permutation
        std::string a = "1123";
        std::string b = "1123";
        while (true) {
            bool r1 = myNextPermutation(a);
            bool r2 = std::next_permutation(b.begin(), b.end());
            assert(r1 == r2);
            assert(a == b);
            if (!r1) {
                break;
            }
        }

        std::cout << "Test 3 | Input: \"aab\" (duplicates) & cross-check \"1123\" with std::next_permutation\n";
        std::cout << "Output for \"aab\": ";
        for (size_t i = 0; i < outDup.size(); ++i) {
            std::cout << outDup[i] << (i + 1 < outDup.size() ? ", " : "");
        }
        std::cout << "\nExpected for \"aab\": aab, aba, baa\n\n";

        assert(outDup == expectedDup);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

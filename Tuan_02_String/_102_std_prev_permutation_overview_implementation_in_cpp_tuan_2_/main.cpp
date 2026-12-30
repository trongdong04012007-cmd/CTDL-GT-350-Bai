#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Tu cai dat thuat toan prev_permutation cho chuoi ky tu theo thu tu tu dien
bool myPrevPermutation(std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return false;
    }

    // Buoc 1: Tim chi so i lon nhat sao cho s[i] > s[i + 1] (pivot)
    int i = n - 2;
    while (i >= 0 && s[i] <= s[i + 1]) {
        --i;
    }

    // Neu khong tim thay pivot, chuoi dang o hoan vi nho nhat -> dao nguoc ve lon nhat
    if (i < 0) {
        std::reverse(s.begin(), s.end());
        return false;
    }

    // Buoc 2: Tim chi so j lon nhat (j > i) sao cho s[j] < s[i]
    int j = n - 1;
    while (s[j] >= s[i]) {
        --j;
    }

    // Buoc 3: Hoan doi s[i] va s[j]
    std::swap(s[i], s[j]);

    // Buoc 4: Dao nguoc doan hau to tu i + 1 den cuoi de thu duoc hau to lon nhat
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Sinh tat ca cac hoan vi duy nhat theo thu tu tu dien giam dan
std::vector<std::string> generateAllPrevPermutations(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }
    std::sort(s.begin(), s.end(), std::greater<char>());
    do {
        result.push_back(s);
    } while (myPrevPermutation(s));
    return result;
}

int main() {
    // Test 1: Truong hop co ban - sinh tat ca hoan vi nguoc cua "cba" va 1 buoc voi "acbd"
    {
        std::string s1 = "cba";
        std::vector<std::string> out1 = generateAllPrevPermutations(s1);
        std::vector<std::string> expected1;
        expected1.push_back("cba");
        expected1.push_back("cab");
        expected1.push_back("bca");
        expected1.push_back("bac");
        expected1.push_back("acb");
        expected1.push_back("abc");

        std::string step = "acbd";
        bool hasPrev = myPrevPermutation(step);

        std::cout << "Test 1 | Input: \"cba\" (all) & \"acbd\" (1 step)\n";
        std::cout << "Output count: " << out1.size() << ", step(\"acbd\"): \"" << step << "\"\n";
        std::cout << "Expected count: 6, step(\"acbd\"): \"abdc\"\n\n";

        assert(out1 == expected1);
        assert(hasPrev && step == "abdc");
    }

    // Test 2: Truong hop bien - chuoi da nho nhat ("abc"), 1 ky tu ("z"), chuoi rong ("")
    {
        std::string sMin = "abc";
        bool hasPrevMin = myPrevPermutation(sMin);

        std::string sOne = "z";
        bool hasPrevOne = myPrevPermutation(sOne);

        std::string sEmpty = "";
        bool hasPrevEmpty = myPrevPermutation(sEmpty);

        std::cout << "Test 2 | Input: \"abc\", \"z\", \"\"\n";
        std::cout << "Output: hasPrev(\"abc\")=" << hasPrevMin << " -> \"" << sMin
                  << "\", hasPrev(\"z\")=" << hasPrevOne << " -> \"" << sOne
                  << "\", hasPrev(\"\")=" << hasPrevEmpty << " -> \"" << sEmpty << "\"\n";
        std::cout << "Expected: false -> \"cba\", false -> \"z\", false -> \"\"\n\n";

        assert(!hasPrevMin && sMin == "cba");
        assert(!hasPrevOne && sOne == "z");
        assert(!hasPrevEmpty && sEmpty == "");
    }

    // Test 3: Truong hop dac biet - ky tu trung lap ("baa") va doi chieu voi std::prev_permutation
    {
        std::string sDup = "baa";
        std::vector<std::string> outDup = generateAllPrevPermutations(sDup);
        std::vector<std::string> expectedDup;
        expectedDup.push_back("baa");
        expectedDup.push_back("aba");
        expectedDup.push_back("aab");

        // Doi chieu tung buoc giua myPrevPermutation va std::prev_permutation
        std::string a = "3211";
        std::string b = "3211";
        while (true) {
            bool r1 = myPrevPermutation(a);
            bool r2 = std::prev_permutation(b.begin(), b.end());
            assert(r1 == r2);
            assert(a == b);
            if (!r1) {
                break;
            }
        }

        std::cout << "Test 3 | Input: \"baa\" (duplicates) & cross-check \"3211\" with std::prev_permutation\n";
        std::cout << "Output for \"baa\": ";
        for (size_t i = 0; i < outDup.size(); ++i) {
            std::cout << outDup[i] << (i + 1 < outDup.size() ? ", " : "");
        }
        std::cout << "\nExpected for \"baa\": baa, aba, aab\n\n";

        assert(outDup == expectedDup);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

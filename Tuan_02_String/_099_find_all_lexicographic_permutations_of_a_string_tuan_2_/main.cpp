#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Sinh hoan vi ke tiep theo thu tu tu dien (tu cai dat, xu ly duoc ky tu trung lap)
bool nextLexPermutation(std::string& s) {
    if (s.size() < 2) {
        return false;
    }

    // Buoc 1: Tim chi so i lon nhat tu phai sang trai sao cho s[i] < s[i + 1]
    int i = static_cast<int>(s.size()) - 2;
    while (i >= 0 && s[i] >= s[i + 1]) {
        --i;
    }
    if (i < 0) {
        return false; // Da la hoan vi lon nhat
    }

    // Buoc 2: Tim chi so j lon nhat ben phai i sao cho s[j] > s[i]
    int j = static_cast<int>(s.size()) - 1;
    while (s[j] <= s[i]) {
        --j;
    }

    // Buoc 3: Hoan doi s[i] va s[j], sau do dao nguoc doan s[i + 1 .. end]
    std::swap(s[i], s[j]);
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Tra ve tat ca hoan vi phan biet cua chuoi s theo thu tu tu dien tang dan
std::vector<std::string> findLexicographicPermutations(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }

    std::sort(s.begin(), s.end());
    do {
        result.push_back(s);
    } while (nextLexPermutation(s));

    return result;
}

void printVector(const std::vector<std::string>& v) {
    if (v.empty()) {
        std::cout << "(empty)";
        return;
    }
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chuoi ky tu phan biet chua sap xep ("BCA")
    {
        std::string s = "BCA";
        std::vector<std::string> out = findLexicographicPermutations(s);
        std::vector<std::string> expected;
        expected.push_back("ABC");
        expected.push_back("ACB");
        expected.push_back("BAC");
        expected.push_back("BCA");
        expected.push_back("CAB");
        expected.push_back("CBA");

        std::cout << "Test 1\nInput: \"" << s << "\"\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Chuoi co ky tu trung lap ("BAA") -> chi sinh 3 hoan vi phan biet
    {
        std::string s = "BAA";
        std::vector<std::string> out = findLexicographicPermutations(s);
        std::vector<std::string> expected;
        expected.push_back("AAB");
        expected.push_back("ABA");
        expected.push_back("BAA");

        std::cout << "Test 2\nInput: \"" << s << "\"\nOutput: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien 1 ky tu ("A") va chuoi rong ("")
    {
        std::string s1 = "A";
        std::string s2 = "";
        std::vector<std::string> o1 = findLexicographicPermutations(s1);
        std::vector<std::string> o2 = findLexicographicPermutations(s2);
        std::vector<std::string> e1(1, "A");
        std::vector<std::string> e2;

        std::cout << "Test 3\nInput: \"" << s1 << "\", \"" << s2 << "\"\nOutput: ";
        printVector(o1);
        std::cout << ", ";
        printVector(o2);
        std::cout << "\nExpected: ";
        printVector(e1);
        std::cout << ", ";
        printVector(e2);
        std::cout << "\n\n";
        assert(o1 == e1 && o2 == e2);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

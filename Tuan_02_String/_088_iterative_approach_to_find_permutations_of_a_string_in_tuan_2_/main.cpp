#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

// Sinh hoan vi ke tiep theo thu tu tu dien (thuat toan Narayana Pandita - lap, khong de quy)
bool nextLexicographicalPermutation(std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return false;
    }

    // Buoc 1: Tim chi so i lon nhat sao cho s[i] < s[i + 1]
    int i = n - 2;
    while (i >= 0 && s[i] >= s[i + 1]) {
        --i;
    }
    if (i < 0) {
        return false; // Da o hoan vi lon nhat (giam dan hoan toan)
    }

    // Buoc 2: Tim chi so j > i lon nhat sao cho s[j] > s[i]
    int j = n - 1;
    while (s[j] <= s[i]) {
        --j;
    }

    // Buoc 3: Hoan doi s[i] va s[j], sau do dao nguoc doan [i + 1 .. n - 1]
    std::swap(s[i], s[j]);
    std::reverse(s.begin() + i + 1, s.end());
    return true;
}

// Tim tat ca hoan vi duy nhat cua chuoi theo cach tiep can lap (Iterative)
std::vector<std::string> findPermutationsIterative(std::string s) {
    std::vector<std::string> result;
    if (s.empty()) {
        return result;
    }

    // Sap xep tang dan de bat dau tu hoan vi nho nhat theo thu tu tu dien
    std::sort(s.begin(), s.end());

    do {
        result.push_back(s);
    } while (nextLexicographicalPermutation(s));

    return result;
}

void printVector(const std::vector<std::string>& v) {
    std::cout << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "\"" << v[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chuoi co ban gom cac ky tu phan biet ("ABC")
    {
        std::string input = "ABC";
        std::vector<std::string> expected;
        expected.push_back("ABC");
        expected.push_back("ACB");
        expected.push_back("BAC");
        expected.push_back("BCA");
        expected.push_back("CAB");
        expected.push_back("CBA");

        std::vector<std::string> output = findPermutationsIterative(input);

        std::cout << "Test 1\n";
        std::cout << "Input: \"" << input << "\"\n";
        std::cout << "Output: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 2: Truong hop bien: chuoi rong va chuoi 1 ky tu
    {
        std::vector<std::string> outEmpty = findPermutationsIterative("");
        std::vector<std::string> outSingle = findPermutationsIterative("Z");
        std::vector<std::string> expSingle(1, "Z");

        std::cout << "Test 2\n";
        std::cout << "Input: \"\" and \"Z\"\n";
        std::cout << "Output: ";
        printVector(outEmpty);
        std::cout << " and ";
        printVector(outSingle);
        std::cout << "\nExpected: [] and [\"Z\"]\n\n";

        assert(outEmpty.empty());
        assert(outSingle == expSingle);
    }

    // Test 3: Chuoi co ky tu trung lap ("BAA") - khong sinh trung hoan vi
    {
        std::string input = "BAA";
        std::vector<std::string> expected;
        expected.push_back("AAB");
        expected.push_back("ABA");
        expected.push_back("BAA");

        std::vector<std::string> output = findPermutationsIterative(input);

        std::cout << "Test 3\n";
        std::cout << "Input: \"" << input << "\"\n";
        std::cout << "Output: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

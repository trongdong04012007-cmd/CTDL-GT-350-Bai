#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Tim tat ca cac chuoi con cua X la hoan vi (anagram) cua Y
std::vector<std::string> findAllPermutationSubstrings(const std::string& X,
                                                      const std::string& Y) {
    std::vector<std::string> result;
    int n = static_cast<int>(X.size());
    int m = static_cast<int>(Y.size());

    if (m == 0 || n < m) {
        return result;
    }

    // Dem tan suat ky tu ASCII cua Y va cua so hien tai tren X
    std::vector<int> countY(256, 0);
    std::vector<int> countWin(256, 0);

    for (int i = 0; i < m; ++i) {
        ++countY[static_cast<unsigned char>(Y[i])];
        ++countWin[static_cast<unsigned char>(X[i])];
    }

    if (countWin == countY) {
        result.push_back(X.substr(0, static_cast<std::size_t>(m)));
    }

    // Truot cua so kich thuoc co dinh m qua phan con lai cua X
    for (int i = m; i < n; ++i) {
        ++countWin[static_cast<unsigned char>(X[i])];
        --countWin[static_cast<unsigned char>(X[i - m])];

        if (countWin == countY) {
            result.push_back(X.substr(static_cast<std::size_t>(i - m + 1),
                                      static_cast<std::size_t>(m)));
        }
    }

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
    // Test 1: Vi du kinh dien voi nhieu hoan vi khac nhau
    {
        std::string X = "XYYZXZYZXXYZ";
        std::string Y = "XYZ";
        std::vector<std::string> expected;
        expected.push_back("YZX");
        expected.push_back("XZY");
        expected.push_back("YZX");
        expected.push_back("XYZ");

        std::vector<std::string> output = findAllPermutationSubstrings(X, Y);

        std::cout << "Test 1\n";
        std::cout << "Input: X = \"" << X << "\", Y = \"" << Y << "\"\n";
        std::cout << "Output: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(output == expected);
    }

    // Test 2: Truong hop bien: Y dai hon X hoac Y rong
    {
        std::vector<std::string> out1 = findAllPermutationSubstrings("ABC", "ABCD");
        std::vector<std::string> out2 = findAllPermutationSubstrings("ABC", "");

        std::cout << "Test 2\n";
        std::cout << "Input: (\"ABC\", \"ABCD\") and (\"ABC\", \"\")\n";
        std::cout << "Output: ";
        printVector(out1);
        std::cout << " and ";
        printVector(out2);
        std::cout << "\nExpected: [] and []\n\n";

        assert(out1.empty());
        assert(out2.empty());
    }

    // Test 3: Truong hop ky tu trung lap trong Y va cua so chong lan nhau
    {
        std::string X = "abaab";
        std::string Y = "aab";
        std::vector<std::string> expected;
        expected.push_back("aba");
        expected.push_back("baa");
        expected.push_back("aab");

        std::vector<std::string> output = findAllPermutationSubstrings(X, Y);

        std::cout << "Test 3\n";
        std::cout << "Input: X = \"" << X << "\", Y = \"" << Y << "\"\n";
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

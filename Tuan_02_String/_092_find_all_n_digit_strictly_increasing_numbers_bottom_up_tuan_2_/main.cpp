#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Cach 1: Top-Down (De quy quay lui tu vi tri dau tien den cuoi)
void topDownHelper(int n, int startDigit, std::string& current,
                   std::vector<std::string>& result) {
    if (static_cast<int>(current.size()) == n) {
        result.push_back(current);
        return;
    }

    // Chu so tiep theo phai >= startDigit va chon du chu so cho phan con lai
    int remaining = n - static_cast<int>(current.size());
    int maxDigit = 10 - remaining;
    for (int d = startDigit; d <= maxDigit; ++d) {
        current.push_back(static_cast<char>('0' + d));
        topDownHelper(n, d + 1, current, result);
        current.pop_back();
    }
}

std::vector<std::string> strictlyIncreasingTopDown(int n) {
    std::vector<std::string> result;
    // Chi co 9 chu so khac 0 (1..9), nen N phai thuoc [1, 9]
    if (n <= 0 || n > 9) {
        return result;
    }
    std::string current;
    current.reserve(static_cast<size_t>(n));
    topDownHelper(n, 1, current, result);
    return result;
}

// Cach 2: Bottom-Up (Quy hoach dong / Xay dung dan tu do dai 1 den do dai N)
std::vector<std::string> strictlyIncreasingBottomUp(int n) {
    std::vector<std::string> result;
    if (n <= 0 || n > 9) {
        return result;
    }

    // Khoi tao tap cac so co 1 chu so: "1", "2", ..., "9"
    std::vector<std::string> dp;
    for (int d = 1; d <= 9; ++d) {
        dp.push_back(std::string(1, static_cast<char>('0' + d)));
    }

    // Mo rong dan do dai tu 2 den n bang cach noi chu so lon hon chu so cuoi
    for (int len = 2; len <= n; ++len) {
        std::vector<std::string> nextDp;
        for (size_t i = 0; i < dp.size(); ++i) {
            int lastDigit = dp[i][dp[i].size() - 1] - '0';
            for (int d = lastDigit + 1; d <= 9; ++d) {
                nextDp.push_back(dp[i] + static_cast<char>('0' + d));
            }
        }
        dp.swap(nextDp);
    }

    return dp;
}

std::string formatVector(const std::vector<std::string>& v) {
    std::string out = "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        out += "\"" + v[i] + "\"";
    }
    out += "]";
    return out;
}

void runTest(int testId, int n, const std::vector<std::string>& expected) {
    std::vector<std::string> topDown = strictlyIncreasingTopDown(n);
    std::vector<std::string> bottomUp = strictlyIncreasingBottomUp(n);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : N = " << n << "\n";
    std::cout << "  Output  : (Top-Down)  " << formatVector(topDown) << "\n";
    std::cout << "            (Bottom-Up) " << formatVector(bottomUp) << "\n";
    std::cout << "  Expected: " << formatVector(expected) << "\n\n";

    assert(topDown == expected);
    assert(bottomUp == expected);
}

int main() {
    // Test 1: N = 1
    {
        std::vector<std::string> expected;
        for (int d = 1; d <= 9; ++d) {
            expected.push_back(std::string(1, static_cast<char>('0' + d)));
        }
        runTest(1, 1, expected);
    }

    // Test 2: N = 8 (so luong bang C(9, 8) = 9)
    {
        std::vector<std::string> expected;
        expected.push_back("12345678");
        expected.push_back("12345679");
        expected.push_back("12345689");
        expected.push_back("12345789");
        expected.push_back("12346789");
        expected.push_back("12356789");
        expected.push_back("12456789");
        expected.push_back("13456789");
        expected.push_back("23456789");
        runTest(2, 8, expected);
    }

    // Test 3: N = 9 (chi co duy nhat 1 so)
    {
        std::vector<std::string> expected;
        expected.push_back("123456789");
        runTest(3, 9, expected);
    }

    // Test 4: Truong hop bien N = 0 va N = 10 (khong hop le / vuot qua 9 chu so)
    {
        std::vector<std::string> expected;
        runTest(4, 0, expected);
        runTest(5, 10, expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

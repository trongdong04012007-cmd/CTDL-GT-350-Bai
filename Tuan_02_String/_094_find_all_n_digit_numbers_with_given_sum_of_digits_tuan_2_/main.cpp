#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui co cat tia nhanh cho bai toan tim so N chu so co tong bang targetSum
void backtrackDigitSum(int n, int remSum, std::string& current,
                       std::vector<std::string>& result) {
    int pos = static_cast<int>(current.size());
    int remDigits = n - pos;

    // Cat tia: tong con lai khong the am hoac vuot qua tong toi da (9 * so chu so con lai)
    if (remSum < 0 || remSum > 9 * remDigits) {
        return;
    }

    if (remDigits == 0) {
        if (remSum == 0) {
            result.push_back(current);
        }
        return;
    }

    // Chu so dau tien khong duoc bang 0 (so co N chu so hop le)
    int startDigit = (pos == 0) ? 1 : 0;
    for (int d = startDigit; d <= 9; ++d) {
        int nextRem = remSum - d;
        int nextDigits = remDigits - 1;
        // Chi di tiep neu phan con lai co the dat duoc bang nextDigits chu so (0..9)
        if (nextRem >= 0 && nextRem <= 9 * nextDigits) {
            current.push_back(static_cast<char>('0' + d));
            backtrackDigitSum(n, nextRem, current, result);
            current.pop_back();
        }
    }
}

std::vector<std::string> findNDigitNumbersWithSum(int n, int targetSum) {
    std::vector<std::string> result;
    if (n <= 0 || targetSum < 1 || targetSum > 9 * n) {
        return result;
    }
    std::string current;
    current.reserve(static_cast<size_t>(n));
    backtrackDigitSum(n, targetSum, current, result);
    return result;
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

void runTest(int testId, int n, int targetSum,
             const std::vector<std::string>& expected) {
    std::vector<std::string> output = findNDigitNumbersWithSum(n, targetSum);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : N = " << n << ", sum = " << targetSum << "\n";
    std::cout << "  Output  : " << formatVector(output) << "\n";
    std::cout << "  Expected: " << formatVector(expected) << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: N = 2, sum = 3
    {
        std::vector<std::string> expected;
        expected.push_back("12");
        expected.push_back("21");
        expected.push_back("30");
        runTest(1, 2, 3, expected);
    }

    // Test 2: N = 3, sum = 2 (chua so 0 o giua va cuoi)
    {
        std::vector<std::string> expected;
        expected.push_back("101");
        expected.push_back("110");
        expected.push_back("200");
        runTest(2, 3, 2, expected);
    }

    // Test 3: N = 2, sum = 15
    {
        std::vector<std::string> expected;
        expected.push_back("69");
        expected.push_back("78");
        expected.push_back("87");
        expected.push_back("96");
        runTest(3, 2, 15, expected);
    }

    // Test 4: Truong hop bien - tong qua lon hoac N = 1
    {
        std::vector<std::string> expectedEmpty;
        runTest(4, 2, 19, expectedEmpty);

        std::vector<std::string> expectedSingle;
        expectedSingle.push_back("5");
        runTest(5, 1, 5, expectedSingle);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

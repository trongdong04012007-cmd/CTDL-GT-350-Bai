#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <utility>
#include <vector>

// Tim hai so co tong lon nhat duoc tao thanh tu tat ca cac chu so cua mang
std::pair<long long, long long> findMaxSumNumbers(std::vector<int> digits) {
    if (digits.empty()) {
        return std::make_pair(0LL, 0LL);
    }

    // Sap xep cac chu so giam dan de cac chu so lon nhat nam o hang cao nhat
    std::sort(digits.begin(), digits.end(), std::greater<int>());

    long long num1 = 0;
    long long num2 = 0;
    for (size_t i = 0; i < digits.size(); ++i) {
        if (i % 2 == 0) {
            num1 = num1 * 10 + digits[i];
        } else {
            num2 = num2 * 10 + digits[i];
        }
    }

    return std::make_pair(num1, num2);
}

void printVector(const std::vector<int>& v) {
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
    // Test 1: So luong chu so chan
    {
        std::vector<int> digits = {4, 6, 2, 7, 9, 8};
        std::pair<long long, long long> out = findMaxSumNumbers(digits);
        std::pair<long long, long long> expected(974LL, 862LL);

        std::cout << "Test 1 | Input: ";
        printVector(digits);
        std::cout << " | Output: (" << out.first << ", " << out.second
                  << "), sum = " << (out.first + out.second)
                  << " | Expected: (" << expected.first << ", " << expected.second
                  << "), sum = " << (expected.first + expected.second) << "\n";

        assert(out == expected);
        assert(out.first + out.second == 1836LL);
    }

    // Test 2: So luong chu so le co chua so 0
    {
        std::vector<int> digits = {9, 2, 5, 6, 0, 4, 7};
        std::pair<long long, long long> out = findMaxSumNumbers(digits);
        std::pair<long long, long long> expected(9640LL, 752LL);

        std::cout << "Test 2 | Input: ";
        printVector(digits);
        std::cout << " | Output: (" << out.first << ", " << out.second
                  << "), sum = " << (out.first + out.second)
                  << " | Expected: (" << expected.first << ", " << expected.second
                  << "), sum = " << (expected.first + expected.second) << "\n";

        assert(out == expected);
        assert(out.first + out.second == 10392LL);
    }

    // Test 3: Truong hop bien (toan so 0 va mang 1 phan tu)
    {
        std::vector<int> digitsZero = {0, 0, 0, 0};
        std::pair<long long, long long> outZero = findMaxSumNumbers(digitsZero);
        std::pair<long long, long long> expectedZero(0LL, 0LL);

        std::cout << "Test 3a | Input: ";
        printVector(digitsZero);
        std::cout << " | Output: (" << outZero.first << ", " << outZero.second
                  << ") | Expected: (" << expectedZero.first << ", " << expectedZero.second << ")\n";
        assert(outZero == expectedZero);

        std::vector<int> digitsOne = {5};
        std::pair<long long, long long> outOne = findMaxSumNumbers(digitsOne);
        std::pair<long long, long long> expectedOne(5LL, 0LL);

        std::cout << "Test 3b | Input: ";
        printVector(digitsOne);
        std::cout << " | Output: (" << outOne.first << ", " << outOne.second
                  << ") | Expected: (" << expectedOne.first << ", " << expectedOne.second << ")\n";
        assert(outOne == expectedOne);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

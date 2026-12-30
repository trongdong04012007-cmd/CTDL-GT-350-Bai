#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Tim tich lon nhat cua mot tap con khac rong trong mang
long long maxProductSubset(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return 0;
    }
    if (n == 1) {
        return static_cast<long long>(nums[0]);
    }

    int zeros = 0;
    int negatives = 0;
    int positives = 0;
    int maxNegative = INT_MIN; // So am co gia tri tuyet doi nho nhat (gan 0 nhat)
    long long product = 1;

    for (int i = 0; i < n; ++i) {
        int val = nums[i];
        if (val == 0) {
            ++zeros;
            continue;
        }

        if (val < 0) {
            ++negatives;
            if (val > maxNegative) {
                maxNegative = val;
            }
        } else {
            ++positives;
        }

        product *= static_cast<long long>(val);
    }

    // Neu tat ca phan tu deu la 0, hoac chi co 1 so am va cac so 0
    if (zeros == n || (negatives == 1 && positives == 0 && zeros > 0)) {
        return 0;
    }

    // Neu so luong so am la le, loai bo so am gan 0 nhat de tich thanh duong
    if (negatives % 2 == 1) {
        product /= static_cast<long long>(maxNegative);
    }

    return product;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang hon hop co so duong, so am le lan va so 0
    {
        std::vector<int> nums = {-6, 4, -5, 8, -10, 0, 8};
        long long expected = 15360;
        long long output = maxProductSubset(nums);

        std::cout << "Test 1\nInput: ";
        printVector(nums);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 2: Mang co 1 so am, so duong va so 0
    {
        std::vector<int> nums = {4, -8, 0, 8};
        long long expected = 32;
        long long output = maxProductSubset(nums);

        std::cout << "Test 2\nInput: ";
        printVector(nums);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);
    }

    // Test 3: Cac truong hop bien (1 so am, 1 so am + so 0, toan so 0, toan so am le)
    {
        std::vector<int> numsOneNegAndZero = {-5, 0};
        long long expected = 0;
        long long output = maxProductSubset(numsOneNegAndZero);

        std::cout << "Test 3\nInput: ";
        printVector(numsOneNegAndZero);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";

        assert(output == expected);
        assert(maxProductSubset(std::vector<int>(1, -5)) == -5);
        assert(maxProductSubset(std::vector<int>{0, 0, 0}) == 0);
        assert(maxProductSubset(std::vector<int>{-2, -3, -4}) == 12);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

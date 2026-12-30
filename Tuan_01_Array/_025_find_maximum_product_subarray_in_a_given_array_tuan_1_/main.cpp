#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

// Tim tich lon nhat cua mot mang con lien tiep (Bien the Kadane: O(n) thoi gian, O(1) bo nho)
long long maxProductSubarray(const std::vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }

    // Luu ca tich lon nhat va tich nho nhat ket thuc tai vi tri hien tai
    // vi so am nhan voi tich nho nhat (rat am) co the tao thanh tich lon nhat
    long long maxEnding = nums[0];
    long long minEnding = nums[0];
    long long best = nums[0];

    for (size_t i = 1; i < nums.size(); ++i) {
        long long curr = nums[i];
        if (curr < 0) {
            std::swap(maxEnding, minEnding);
        }

        maxEnding = std::max(curr, maxEnding * curr);
        minEnding = std::min(curr, minEnding * curr);
        best = std::max(best, maxEnding);
    }

    return best;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, long long expected) {
    long long output = maxProductSubarray(nums);
    std::cout << "Test " << testId << " | Input: ";
    printArray(nums);
    std::cout << " | Output: " << output << " | Expected: " << expected << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Mang co ca so am, so duong va so 0
    runTest(1, {-6, 4, -5, 8, -10, 0, 8}, 1600);

    // Test 2: Mang co ban voi mot so am chia doi mang
    runTest(2, {2, 3, -2, 4}, 6);

    // Test 3: Mang chua so 0 va so am, ket qua la 0
    runTest(3, {-2, 0, -1}, 0);

    // Test 4: Mang toan so am (so luong le phan tu am)
    runTest(4, {-4, -3, -2}, 12);

    // Test 5: Truong hop bien (1 phan tu am, mang rong)
    runTest(5, {-5}, -5);
    runTest(6, {}, 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

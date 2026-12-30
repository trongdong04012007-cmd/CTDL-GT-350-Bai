#include <iostream>
#include <vector>
#include <unordered_set>
#include <cassert>

// Kiem tra xem mang co tao thanh mot day cac so nguyen lien tiep hay khong
bool isConsecutiveIntegers(const std::vector<int>& nums) {
    if (nums.empty()) {
        return false;
    }

    int minVal = nums[0];
    int maxVal = nums[0];
    for (size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] < minVal) {
            minVal = nums[i];
        }
        if (nums[i] > maxVal) {
            maxVal = nums[i];
        }
    }

    // So luong phan tu phai bang dung (max - min + 1)
    long long expectedCount = static_cast<long long>(maxVal) - static_cast<long long>(minVal) + 1;
    if (expectedCount != static_cast<long long>(nums.size())) {
        return false;
    }

    // Kiem tra tinh duy nhat cua tat ca cac phan tu
    std::unordered_set<int> seen;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (!seen.insert(nums[i]).second) {
            return false;
        }
    }

    return true;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, bool expected) {
    bool actual = isConsecutiveIntegers(nums);
    std::cout << "Test " << testId << " | Input: ";
    printVector(nums);
    std::cout << " | Output: " << (actual ? "true" : "false")
              << " | Expected: " << (expected ? "true" : "false") << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Day so nguyen lien tiep gom ca so am va khong theo thu tu
    runTest(1, {-1, 5, 4, 2, 0, 3, 1}, true);

    // Test 2: Co phan tu trung lap trong khoang [min, max]
    runTest(2, {4, 2, 4, 3, 1}, false);

    // Test 3: Thieu phan tu o giua (bi ngat quang)
    runTest(3, {10, 12, 13, 14}, false);

    // Test 4: Truong hop bien 1 phan tu va mang rong
    runTest(4, {7}, true);
    runTest(5, {}, false);

    std::cout << "All tests passed!\n";
    return 0;
}

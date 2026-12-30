#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tinh tong lon nhat cua mang con cat ngang qua vi tri mid
long long maxCrossingSum(const std::vector<int>& nums, int left, int mid, int right) {
    long long sum = 0;
    long long bestLeft = nums[mid];
    for (int i = mid; i >= left; --i) {
        sum += nums[i];
        if (sum > bestLeft) {
            bestLeft = sum;
        }
    }

    sum = 0;
    long long bestRight = nums[mid + 1];
    for (int i = mid + 1; i <= right; ++i) {
        sum += nums[i];
        if (sum > bestRight) {
            bestRight = sum;
        }
    }

    return bestLeft + bestRight;
}

// Tim tong mang con lien tiep lon nhat bang Chia de tri
long long maxSubarraySumHelper(const std::vector<int>& nums, int left, int right) {
    if (left == right) {
        return nums[left];
    }

    int mid = left + (right - left) / 2;
    long long leftMax = maxSubarraySumHelper(nums, left, mid);
    long long rightMax = maxSubarraySumHelper(nums, mid + 1, right);
    long long crossMax = maxCrossingSum(nums, left, mid, right);

    return std::max(leftMax, std::max(rightMax, crossMax));
}

long long maxSubarraySum(const std::vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }
    return maxSubarraySumHelper(nums, 0, static_cast<int>(nums.size()) - 1);
}

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, long long expected) {
    long long actual = maxSubarraySum(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "Output: " << actual << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(actual == expected);
}

int main() {
    runTest(1, {2, -4, 1, 9, -6, 7, -3}, 11);
    runTest(2, {-2, 1, -3, 4, -1, 2, 1, -5, 4}, 6);
    runTest(3, {-5, -2, -8, -1, -4}, -1);
    runTest(4, {7}, 7);
    runTest(5, {}, 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tim tong lon nhat cua mang con lien tiep trong mang vong (Circular Subarray)
// Tra ve pair<bool, long long>: (mang co it nhat 1 phan tu hay khong, tong lon nhat)
std::pair<bool, long long> maxCircularSubarraySum(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return std::make_pair(false, 0LL);
    }

    long long totalSum = nums[0];
    long long curMax = nums[0], maxSum = nums[0];
    long long curMin = nums[0], minSum = nums[0];

    for (int i = 1; i < n; ++i) {
        long long x = nums[i];
        totalSum += x;

        // Kadane tim mang con tong lon nhat (truong hop khong vong)
        curMax = std::max(x, curMax + x);
        maxSum = std::max(maxSum, curMax);

        // Kadane tim mang con tong nho nhat (de suy ra truong hop vong)
        curMin = std::min(x, curMin + x);
        minSum = std::min(minSum, curMin);
    }

    // Neu tat ca phan tu deu am (maxSum < 0), khong duoc chon mang rong (totalSum - minSum == 0)
    if (maxSum < 0) {
        return std::make_pair(true, maxSum);
    }

    return std::make_pair(true, std::max(maxSum, totalSum - minSum));
}

void printVector(const std::vector<int>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, bool expectedValid, long long expectedSum) {
    std::pair<bool, long long> result = maxCircularSubarraySum(nums);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    if (result.first) {
        std::cout << result.second;
    } else {
        std::cout << "Empty input";
    }
    std::cout << "\n";
    std::cout << "  Expected: ";
    if (expectedValid) {
        std::cout << expectedSum;
    } else {
        std::cout << "Empty input";
    }
    std::cout << "\n\n";

    assert(result.first == expectedValid);
    if (expectedValid) {
        assert(result.second == expectedSum);
    }
}

int main() {
    // Test 1: Ket qua nam o doan vong qua cuoi mang ve dau mang
    runTest(1, std::vector<int>{2, 1, -5, 4, -3, 1, -3, 4, -1}, true, 6LL);

    // Test 2: Mang vong co dien hinh
    runTest(2, std::vector<int>{8, -8, 9, -9, 10, -11, 12}, true, 22LL);

    // Test 3: Tat ca phan tu deu am
    runTest(3, std::vector<int>{-3, -2, -5}, true, -2LL);

    // Test 4: Truong hop bien - 1 phan tu va mang rong
    runTest(4, std::vector<int>{5}, true, 5LL);
    runTest(5, std::vector<int>{}, false, 0LL);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

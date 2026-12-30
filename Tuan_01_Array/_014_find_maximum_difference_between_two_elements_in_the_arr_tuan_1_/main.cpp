#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tim hieu lon nhat (nums[j] - nums[i]) sao cho j > i
// Tra ve pair<bool, long long>: (co it nhat 2 phan tu hay khong, hieu lon nhat)
std::pair<bool, long long> findMaxDifference(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n < 2) {
        return std::make_pair(false, 0LL);
    }

    long long minSoFar = nums[0];
    long long maxDiff = static_cast<long long>(nums[1]) - nums[0];

    // Duyet tu trai sang phai, luon giu gia tri nho nhat da gap truoc vi tri j
    for (int j = 1; j < n; ++j) {
        long long currentDiff = static_cast<long long>(nums[j]) - minSoFar;
        if (currentDiff > maxDiff) {
            maxDiff = currentDiff;
        }
        if (nums[j] < minSoFar) {
            minSoFar = nums[j];
        }
    }

    return std::make_pair(true, maxDiff);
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

void runTest(int testId, const std::vector<int>& nums, bool expectedValid, long long expectedDiff) {
    std::pair<bool, long long> result = findMaxDifference(nums);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    if (result.first) {
        std::cout << result.second;
    } else {
        std::cout << "Invalid (n < 2)";
    }
    std::cout << "\n";
    std::cout << "  Expected: ";
    if (expectedValid) {
        std::cout << expectedDiff;
    } else {
        std::cout << "Invalid (n < 2)";
    }
    std::cout << "\n\n";

    assert(result.first == expectedValid);
    if (expectedValid) {
        assert(result.second == expectedDiff);
    }
}

int main() {
    // Test 1: Truong hop co ban
    runTest(1, std::vector<int>{2, 7, 9, 5, 1, 3, 5}, true, 7LL);

    // Test 2: Mang giam dan hoan toan (hieu lon nhat van am)
    runTest(2, std::vector<int>{10, 8, 5, 2}, true, -2LL);

    // Test 3: Mang chua so am
    runTest(3, std::vector<int>{-5, -1, -8, 4, -2}, true, 12LL);

    // Test 4: Truong hop bien - mang it hon 2 phan tu
    runTest(4, std::vector<int>{5}, false, 0LL);
    runTest(5, std::vector<int>{}, false, 0LL);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

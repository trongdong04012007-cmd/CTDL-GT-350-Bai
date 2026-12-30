#include <cassert>
#include <iostream>
#include <vector>

// Tim chi so chia splitIdx (1 <= splitIdx <= n - 1) sao cho tong [0..splitIdx-1] == tong [splitIdx..n-1]
// Tra ve -1 neu khong ton tai cach chia hop le
int findEqualSumPartitionIndex(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n < 2) {
        return -1;
    }

    long long totalSum = 0;
    for (int i = 0; i < n; ++i) {
        totalSum += nums[i];
    }

    long long leftSum = 0;
    // Chi duyet toi n - 2 de dam bao ca hai mang con deu khac rong
    for (int i = 0; i < n - 1; ++i) {
        leftSum += nums[i];
        long long rightSum = totalSum - leftSum;
        if (leftSum == rightSum) {
            return i + 1;
        }
    }

    return -1;
}

void printArray(const std::vector<int>& arr, int start, int end) {
    std::cout << "[";
    for (int i = start; i < end; ++i) {
        std::cout << arr[i] << (i + 1 < end ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, int expectedSplitIdx) {
    int output = findEqualSumPartitionIndex(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printArray(nums, 0, static_cast<int>(nums.size()));
    std::cout << "\n";
    std::cout << "  Output  : splitIdx = " << output;
    if (output != -1) {
        std::cout << " -> ";
        printArray(nums, 0, output);
        std::cout << " & ";
        printArray(nums, output, static_cast<int>(nums.size()));
    }
    std::cout << "\n";
    std::cout << "  Expected: splitIdx = " << expectedSplitIdx << "\n";
    assert(output == expectedSplitIdx);
}

int main() {
    // Test 1: Truong hop co ban chia thanh [6, -4] va [-3, 2, 3] (cung tong = 2)
    runTest(1, {6, -4, -3, 2, 3}, 2);

    // Test 2: Truong hop khong the chia thanh hai mang con cung tong
    runTest(2, {1, 2, 3, 4}, -1);

    // Test 3: Truong hop dac biet voi so am va tong bang 0 ([3, -3] va [1, -1])
    runTest(3, {3, -3, 1, -1}, 2);

    // Test 4: Truong hop bien mang 1 phan tu (khong chia duoc 2 mang con khac rong)
    runTest(4, {5}, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

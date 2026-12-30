#include <cassert>
#include <iostream>
#include <vector>

struct MaxSubarrayResult {
    bool valid;
    long long maxSum;
    std::vector<int> subarray;

    MaxSubarrayResult(bool v, long long s, const std::vector<int>& sub)
        : valid(v), maxSum(s), subarray(sub) {}
};

// Thuat toan Kadane tim va truy vet mang con lien tiep co tong lon nhat
MaxSubarrayResult findMaxSumSubarray(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return MaxSubarrayResult(false, 0LL, std::vector<int>());
    }

    long long currentSum = nums[0];
    long long maxSum = nums[0];
    int tempStart = 0;
    int bestStart = 0;
    int bestEnd = 0;

    for (int i = 1; i < n; ++i) {
        // Neu bat dau mang con moi tai i tot hon viec noi tiep mang con truoc do
        if (nums[i] > currentSum + nums[i]) {
            currentSum = nums[i];
            tempStart = i;
        } else {
            currentSum += nums[i];
        }

        if (currentSum > maxSum) {
            maxSum = currentSum;
            bestStart = tempStart;
            bestEnd = i;
        }
    }

    std::vector<int> sub(nums.begin() + bestStart, nums.begin() + bestEnd + 1);
    return MaxSubarrayResult(true, maxSum, sub);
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

void runTest(int testId, const std::vector<int>& nums, bool expectedValid,
             long long expectedSum, const std::vector<int>& expectedSub) {
    MaxSubarrayResult res = findMaxSumSubarray(nums);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";
    if (res.valid) {
        std::cout << "  Output  : sum = " << res.maxSum << ", subarray = ";
        printVector(res.subarray);
        std::cout << "\n";
    } else {
        std::cout << "  Output  : Empty input\n";
    }
    if (expectedValid) {
        std::cout << "  Expected: sum = " << expectedSum << ", subarray = ";
        printVector(expectedSub);
        std::cout << "\n\n";
    } else {
        std::cout << "  Expected: Empty input\n\n";
    }

    assert(res.valid == expectedValid);
    if (expectedValid) {
        assert(res.maxSum == expectedSum);
        assert(res.subarray == expectedSub);
    }
}

int main() {
    // Test 1: Mang co ca so am va duong (bai toan Kadane kinh dien)
    runTest(1, std::vector<int>{-2, 1, -3, 4, -1, 2, 1, -5, 4},
               true, 6LL, std::vector<int>{4, -1, 2, 1});

    // Test 2: Tat ca phan tu deu am (chon phan tu lon nhat)
    runTest(2, std::vector<int>{-8, -3, -6, -2, -5, -4},
               true, -2LL, std::vector<int>{-2});

    // Test 3: Co nhieu doan duong tach biet
    runTest(3, std::vector<int>{8, -7, -3, 5, 6, -2, 3, -4, 2},
               true, 12LL, std::vector<int>{5, 6, -2, 3});

    // Test 4: Truong hop bien - mang rong
    runTest(4, std::vector<int>{},
               false, 0LL, std::vector<int>{});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

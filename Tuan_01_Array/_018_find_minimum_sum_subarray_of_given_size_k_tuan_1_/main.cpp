#include <cassert>
#include <iostream>
#include <vector>

// Ket qua luu trang thai hop le, tong nho nhat va chi so doan con [startIdx, endIdx]
struct MinSubarrayResult {
    bool valid;
    long long minSum;
    int startIdx;
    int endIdx;
};

// Tim mang con co kich thuoc co dinh k sao cho tong cac phan tu la nho nhat
// Su dung cua so truot kich thuoc k voi do phuc tap O(n)
MinSubarrayResult findMinSumSubarray(const std::vector<int>& nums, int k) {
    MinSubarrayResult res;
    res.valid = false;
    res.minSum = 0;
    res.startIdx = -1;
    res.endIdx = -1;

    int n = static_cast<int>(nums.size());
    if (k <= 0 || k > n) {
        return res;
    }

    // Tinh tong cua so dau tien gom k phan tu [0 .. k-1]
    long long windowSum = 0;
    for (int i = 0; i < k; ++i) {
        windowSum += nums[i];
    }

    res.valid = true;
    res.minSum = windowSum;
    res.startIdx = 0;
    res.endIdx = k - 1;

    // Truot cua so qua cac phan tu con lai: them phan tu moi, bot phan tu cu nhat
    for (int i = k; i < n; ++i) {
        windowSum += static_cast<long long>(nums[i]) - static_cast<long long>(nums[i - k]);
        if (windowSum < res.minSum) {
            res.minSum = windowSum;
            res.startIdx = i - k + 1;
            res.endIdx = i;
        }
    }

    return res;
}

static void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

static void runTest(int testId, const std::vector<int>& nums, int k,
                    bool expectedValid, long long expectedSum,
                    int expectedStart, int expectedEnd) {
    MinSubarrayResult actual = findMinSumSubarray(nums, k);
    std::cout << "Test " << testId << ": Input = ";
    printArray(nums);
    std::cout << ", k = " << k << "\n";
    std::cout << "  Output   : valid = " << (actual.valid ? "true" : "false")
              << ", minSum = " << actual.minSum
              << ", range = [" << actual.startIdx << ", " << actual.endIdx << "]\n";
    std::cout << "  Expected : valid = " << (expectedValid ? "true" : "false")
              << ", minSum = " << expectedSum
              << ", range = [" << expectedStart << ", " << expectedEnd << "]\n";

    assert(actual.valid == expectedValid);
    assert(actual.minSum == expectedSum);
    assert(actual.startIdx == expectedStart);
    assert(actual.endIdx == expectedEnd);
}

int main() {
    // Test 1: Truong hop co ban voi mang so nguyen duong
    std::vector<int> a1 = {10, 4, 2, 5, 6, 3, 8, 1};
    runTest(1, a1, 3, true, 11, 1, 3);

    // Test 2: Mang co chua so am
    std::vector<int> a2 = {-4, 2, -5, 1, 3, -7, 2};
    runTest(2, a2, 2, true, -5, 5, 6);

    // Test 3: Truong hop bien k bang dung kich thuoc mang
    std::vector<int> a3 = {3, -1, 4};
    runTest(3, a3, 3, true, 6, 0, 2);

    // Test 4: Truong hop dac biet k lon hon kich thuoc mang (khong hop le)
    std::vector<int> a4 = {1, 2};
    runTest(4, a4, 5, false, 0, -1, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <vector>

// Tim hieu tuyet doi lon nhat giua tong cua hai mang con lien tiep khong giao nhau
long long findMaxAbsDiffSubarrays(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n < 2) {
        return 0;
    }

    std::vector<long long> leftMax(n), leftMin(n), rightMax(n), rightMin(n);

    // Tinh tong mang con lon nhat va nho nhat ket thuc tai hoac truoc chi so i (tu trai sang phai)
    long long curMax = nums[0];
    long long curMin = nums[0];
    leftMax[0] = nums[0];
    leftMin[0] = nums[0];

    for (int i = 1; i < n; ++i) {
        long long val = nums[i];
        curMax = std::max(val, curMax + val);
        leftMax[i] = std::max(leftMax[i - 1], curMax);

        curMin = std::min(val, curMin + val);
        leftMin[i] = std::min(leftMin[i - 1], curMin);
    }

    // Tinh tong mang con lon nhat va nho nhat bat dau tai hoac sau chi so i (tu phai sang trai)
    curMax = nums[n - 1];
    curMin = nums[n - 1];
    rightMax[n - 1] = nums[n - 1];
    rightMin[n - 1] = nums[n - 1];

    for (int i = n - 2; i >= 0; --i) {
        long long val = nums[i];
        curMax = std::max(val, curMax + val);
        rightMax[i] = std::max(rightMax[i + 1], curMax);

        curMin = std::min(val, curMin + val);
        rightMin[i] = std::min(rightMin[i + 1], curMin);
    }

    // Xet moi diem chia i giua [0..i] va [i+1..n-1]
    long long maxAbsDiff = 0;
    for (int i = 0; i < n - 1; ++i) {
        long long diff1 = std::llabs(leftMax[i] - rightMin[i + 1]);
        long long diff2 = std::llabs(rightMax[i + 1] - leftMin[i]);
        maxAbsDiff = std::max(maxAbsDiff, std::max(diff1, diff2));
    }

    return maxAbsDiff;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << (i + 1 < arr.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, long long expected) {
    long long output = findMaxAbsDiffSubarrays(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "  Output  : " << output << "\n";
    std::cout << "  Expected: " << expected << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban hon hop so am va duong
    // [6, -3, 5] (tong 8) va [-9, 3, 4, -1, -8] (tong -11) => |8 - (-11)| = 19
    runTest(1, {-3, -2, 6, -3, 5, -9, 3, 4, -1, -8, 2}, 19);

    // Test 2: Mang 2 phan tu duong
    runTest(2, {10, 2}, 8);

    // Test 3: Mang toan so am
    // [-1] (tong -1) va [-2, -3, -4] (tong -9) => |-1 - (-9)| = 8
    runTest(3, {-1, -2, -3, -4}, 8);

    // Test 4: Truong hop bien mang chi co 1 phan tu (khong chia duoc 2 mang con)
    runTest(4, {5}, 0);

    std::cout << "All tests passed!\n";
    return 0;
}

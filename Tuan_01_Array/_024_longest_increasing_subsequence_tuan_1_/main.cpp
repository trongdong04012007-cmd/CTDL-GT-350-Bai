#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim do dai va mot day con tang nghiem ngat dai nhat bang Binary Search (O(n log n))
std::vector<int> longestIncreasingSubsequence(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return {};
    }

    // tailIndices[k] luu chi so cua phan tu ket thuc nho nhat cho LIS do dai k + 1
    std::vector<int> tailIndices;
    // parent[i] luu chi so phan tu dung ngay truoc nums[i] trong LIS
    std::vector<int> parent(n, -1);

    for (int i = 0; i < n; ++i) {
        // Tim vi tri dau tien co nums[tailIndices[pos]] >= nums[i] (lower_bound)
        int lo = 0;
        int hi = static_cast<int>(tailIndices.size());
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (nums[tailIndices[mid]] < nums[i]) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }

        if (lo > 0) {
            parent[i] = tailIndices[lo - 1];
        }

        if (lo == static_cast<int>(tailIndices.size())) {
            tailIndices.push_back(i);
        } else {
            tailIndices[lo] = i;
        }
    }

    // Truy vet nguoc de lay day con tang dai nhat
    std::vector<int> lis;
    for (int curr = tailIndices.back(); curr != -1; curr = parent[curr]) {
        lis.push_back(nums[curr]);
    }
    std::reverse(lis.begin(), lis.end());
    return lis;
}

bool isStrictlyIncreasing(const std::vector<int>& seq) {
    for (size_t i = 1; i < seq.size(); ++i) {
        if (seq[i] <= seq[i - 1]) {
            return false;
        }
    }
    return true;
}

bool isSubsequence(const std::vector<int>& sub, const std::vector<int>& arr) {
    size_t j = 0;
    for (size_t i = 0; i < arr.size() && j < sub.size(); ++i) {
        if (arr[i] == sub[j]) {
            ++j;
        }
    }
    return j == sub.size();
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

void runTest(int testId, const std::vector<int>& nums, int expectedLength) {
    std::vector<int> lis = longestIncreasingSubsequence(nums);
    int len = static_cast<int>(lis.size());
    std::cout << "Test " << testId << " | Input: ";
    printArray(nums);
    std::cout << " | Output Length: " << len << " (LIS: ";
    printArray(lis);
    std::cout << ") | Expected Length: " << expectedLength << "\n";

    assert(len == expectedLength);
    assert(isStrictlyIncreasing(lis));
    assert(isSubsequence(lis, nums));
}

int main() {
    // Test 1: Day kinh dien gom nhieu nhanh tang dan xen ke
    runTest(1, {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15}, 6);

    // Test 2: Mang co ban voi phan tu khong lien tiep
    runTest(2, {10, 9, 2, 5, 3, 7, 101, 18}, 4);

    // Test 3: Truong hop bien (mang rong, 1 phan tu, cac phan tu trung nhau, giam dan)
    runTest(3, {}, 0);
    runTest(4, {42}, 1);
    runTest(5, {7, 7, 7, 7}, 1);
    runTest(6, {5, 4, 3, 2, 1}, 1);

    // Test 7: Mang chua so am
    runTest(7, {-5, -2, -10, -1, 0, -3, 2}, 5);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

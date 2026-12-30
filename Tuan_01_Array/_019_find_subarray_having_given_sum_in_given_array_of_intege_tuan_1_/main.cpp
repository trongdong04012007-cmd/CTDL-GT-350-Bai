#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// Ket qua luu trang thai tim thay va chi so doan con [startIdx, endIdx]
struct SubarraySumResult {
    bool found;
    int startIdx;
    int endIdx;
};

// Tim mot mang con lien tiep co tong bang target trong mang so nguyen (co the am/duong/0)
// Su dung Tong tien to (Prefix Sum) ket hop bang bam (unordered_map) voi do phuc tap O(n)
SubarraySumResult findSubarrayWithGivenSum(const std::vector<int>& nums, long long target) {
    SubarraySumResult res;
    res.found = false;
    res.startIdx = -1;
    res.endIdx = -1;

    // Luu vi tri xuat hien dau tien cua moi gia tri prefix sum
    std::unordered_map<long long, int> prefixFirstIndex;
    prefixFirstIndex[0] = -1;

    long long currentSum = 0;
    int n = static_cast<int>(nums.size());

    for (int i = 0; i < n; ++i) {
        currentSum += nums[i];

        // Neu ton tai prefix sum = currentSum - target thi doan con sau vi tri do co tong = target
        long long needed = currentSum - target;
        std::unordered_map<long long, int>::const_iterator it = prefixFirstIndex.find(needed);
        if (it != prefixFirstIndex.end()) {
            res.found = true;
            res.startIdx = it->second + 1;
            res.endIdx = i;
            return res;
        }

        // Chi luu lan xuat hien dau tien de uu tien doan con co vi tri ket thuc som nhat
        if (prefixFirstIndex.find(currentSum) == prefixFirstIndex.end()) {
            prefixFirstIndex[currentSum] = i;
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

static void runTest(int testId, const std::vector<int>& nums, long long target,
                    bool expectedFound, int expectedStart, int expectedEnd) {
    SubarraySumResult actual = findSubarrayWithGivenSum(nums, target);
    std::cout << "Test " << testId << ": Input = ";
    printArray(nums);
    std::cout << ", target = " << target << "\n";
    std::cout << "  Output   : found = " << (actual.found ? "true" : "false")
              << ", range = [" << actual.startIdx << ", " << actual.endIdx << "]\n";
    std::cout << "  Expected : found = " << (expectedFound ? "true" : "false")
              << ", range = [" << expectedStart << ", " << expectedEnd << "]\n";

    assert(actual.found == expectedFound);
    assert(actual.startIdx == expectedStart);
    assert(actual.endIdx == expectedEnd);

    // Kiem tra lai tong thuc te cua doan con neu tim thay
    if (actual.found) {
        long long checkSum = 0;
        for (int i = actual.startIdx; i <= actual.endIdx; ++i) {
            checkSum += nums[i];
        }
        assert(checkSum == target);
    }
}

int main() {
    // Test 1: Mang khong am co phan tu 0 o giua
    std::vector<int> a1 = {2, 6, 0, 9, 7, 3, 1, 4, 1, 10};
    runTest(1, a1, 15, true, 1, 3);

    // Test 2: Mang co ca so am va target am
    std::vector<int> a2 = {10, 2, -2, -20, 10};
    runTest(2, a2, -10, true, 0, 3);

    // Test 3: Khong ton tai mang con nao co tong bang target
    std::vector<int> a3 = {1, 2, 3};
    runTest(3, a3, 7, false, -1, -1);

    // Test 4: Truong hop bien - mang rong
    std::vector<int> a4;
    runTest(4, a4, 0, false, -1, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

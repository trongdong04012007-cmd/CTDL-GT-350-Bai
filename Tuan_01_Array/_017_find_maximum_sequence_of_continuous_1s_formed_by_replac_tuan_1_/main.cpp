#include <cassert>
#include <iostream>
#include <vector>

// Ket qua luu do dai lon nhat va chi so doan con [startIdx, endIdx]
struct SequenceResult {
    int maxLength;
    int startIdx;
    int endIdx;
};

// Tim day con lien tiep chua toan so 1 dai nhat bang cach thay toi da k so 0 thanh 1
// Su dung ky thuat cua so truot (Sliding Window) voi do phuc tap O(n)
SequenceResult findLongestSequence(const std::vector<int>& nums, int k) {
    SequenceResult res;
    res.maxLength = 0;
    res.startIdx = -1;
    res.endIdx = -1;

    int n = static_cast<int>(nums.size());
    if (n == 0 || k < 0) {
        return res;
    }

    int left = 0;
    int zeroCount = 0;

    for (int right = 0; right < n; ++right) {
        // Dem so luong chu so 0 trong cua so hien tai
        if (nums[right] == 0) {
            ++zeroCount;
        }

        // Thu hep cua so tu ben trai neu so luong so 0 vuot qua k
        while (zeroCount > k) {
            if (nums[left] == 0) {
                --zeroCount;
            }
            ++left;
        }

        // Cap nhat ket qua neu tim thay cua so dai hon
        int currentLen = right - left + 1;
        if (currentLen > res.maxLength) {
            res.maxLength = currentLen;
            res.startIdx = left;
            res.endIdx = right;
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
                    int expectedLen, int expectedStart, int expectedEnd) {
    SequenceResult actual = findLongestSequence(nums, k);
    std::cout << "Test " << testId << ": Input = ";
    printArray(nums);
    std::cout << ", k = " << k << "\n";
    std::cout << "  Output   : length = " << actual.maxLength
              << ", range = [" << actual.startIdx << ", " << actual.endIdx << "]\n";
    std::cout << "  Expected : length = " << expectedLen
              << ", range = [" << expectedStart << ", " << expectedEnd << "]\n";

    assert(actual.maxLength == expectedLen);
    assert(actual.startIdx == expectedStart);
    assert(actual.endIdx == expectedEnd);
}

int main() {
    // Test 1: Truong hop co ban voi mang nhi phan va k = 2
    std::vector<int> a1 = {1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0};
    runTest(1, a1, 2, 10, 0, 9);

    // Test 2: Truong hop k = 0 (khong duoc thay the so 0 nao)
    std::vector<int> a2 = {1, 1, 0, 1, 1, 1, 0, 1};
    runTest(2, a2, 0, 3, 3, 5);

    // Test 3: Mang toan so 0 voi k = 1
    std::vector<int> a3 = {0, 0, 0};
    runTest(3, a3, 1, 1, 0, 0);

    // Test 4: Truong hop bien - mang rong
    std::vector<int> a4;
    runTest(4, a4, 2, 0, -1, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

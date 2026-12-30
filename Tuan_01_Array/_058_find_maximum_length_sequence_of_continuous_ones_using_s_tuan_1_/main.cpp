#include <iostream>
#include <vector>
#include <cassert>

// Tim day so 1 lien tiep dai nhat khi duoc phep thay the toi da k so 0 bang so 1 (Sliding Window)
int findMaxContinuousOnes(const std::vector<int>& arr, int k, int& bestStart, int& bestEnd) {
    bestStart = -1;
    bestEnd = -1;
    if (arr.empty() || k < 0) {
        return 0;
    }

    int left = 0;
    int zeroCount = 0;
    int maxLen = 0;
    int n = static_cast<int>(arr.size());

    for (int right = 0; right < n; ++right) {
        if (arr[right] == 0) {
            ++zeroCount;
        }

        // Thu hep cua so tu ben trai neu so luong so 0 vuot qua k
        while (zeroCount > k) {
            if (arr[left] == 0) {
                --zeroCount;
            }
            ++left;
        }

        // Cap nhat do dai lon nhat va vi tri cua so hop le
        int curLen = right - left + 1;
        if (curLen > maxLen) {
            maxLen = curLen;
            bestStart = left;
            bestEnd = right;
        }
    }

    return maxLen;
}

static void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << arr[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban voi k = 2
    {
        std::vector<int> arr = {1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0};
        int k = 2;
        int start = -1, end = -1;
        int maxLen = findMaxContinuousOnes(arr, k, start, end);

        std::cout << "Test 1 | Input: arr=";
        printArray(arr);
        std::cout << ", k=" << k << " | Output: maxLen=" << maxLen
                  << " [" << start << ".." << end << "]"
                  << " | Expected: maxLen=10 [0..9]\n";

        assert(maxLen == 10);
        assert(start == 0 && end == 9);
    }

    // Test 2: Truong hop k = 1 (chi duoc thay the toi da 1 so 0)
    {
        std::vector<int> arr = {0, 0, 1, 0, 1, 1, 1, 0, 1, 1};
        int k = 1;
        int start = -1, end = -1;
        int maxLen = findMaxContinuousOnes(arr, k, start, end);

        std::cout << "Test 2 | Input: arr=";
        printArray(arr);
        std::cout << ", k=" << k << " | Output: maxLen=" << maxLen
                  << " [" << start << ".." << end << "]"
                  << " | Expected: maxLen=6 [4..9]\n";

        assert(maxLen == 6);
        assert(start == 4 && end == 9);
    }

    // Test 3: Truong hop bien: mang rong, k = 0 tren mang toan 0, mang toan 1
    {
        std::vector<int> emptyArr = {};
        int s0 = -1, e0 = -1;
        int len0 = findMaxContinuousOnes(emptyArr, 1, s0, e0);
        std::cout << "Test 3a | Input: arr=[], k=1 | Output: maxLen=" << len0
                  << " | Expected: maxLen=0\n";
        assert(len0 == 0 && s0 == -1 && e0 == -1);

        std::vector<int> allZeros = {0, 0, 0};
        int s1 = -1, e1 = -1;
        int len1 = findMaxContinuousOnes(allZeros, 0, s1, e1);
        std::cout << "Test 3b | Input: arr=[0, 0, 0], k=0 | Output: maxLen=" << len1
                  << " | Expected: maxLen=0\n";
        assert(len1 == 0 && s1 == -1 && e1 == -1);

        std::vector<int> allOnes = {1, 1, 1, 1};
        int s2 = -1, e2 = -1;
        int len2 = findMaxContinuousOnes(allOnes, 1, s2, e2);
        std::cout << "Test 3c | Input: arr=[1, 1, 1, 1], k=1 | Output: maxLen=" << len2
                  << " [" << s2 << ".." << e2 << "]"
                  << " | Expected: maxLen=4 [0..3]\n";
        assert(len2 == 4 && s2 == 0 && e2 == 3);
    }

    // Test 4: k lon hon tong so luong so 0 trong mang
    {
        std::vector<int> arr = {0, 1, 0, 1};
        int k = 5;
        int start = -1, end = -1;
        int maxLen = findMaxContinuousOnes(arr, k, start, end);

        std::cout << "Test 4 | Input: arr=";
        printArray(arr);
        std::cout << ", k=" << k << " | Output: maxLen=" << maxLen
                  << " [" << start << ".." << end << "]"
                  << " | Expected: maxLen=4 [0..3]\n";

        assert(maxLen == 4 && start == 0 && end == 3);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

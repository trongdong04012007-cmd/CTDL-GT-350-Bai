#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

struct SequenceResult {
    int maxLength;
    int startIndex;
    int endIndex;
};

// Tim day con lien tiep chua toan so 1 dai nhat khi duoc phep thay the toi da k so 0 thanh 1
// Su dung ky thuat cua so truot (Sliding Window) voi do phuc tap O(n)
SequenceResult findMaxContinuousOnes(const std::vector<int>& arr, int k) {
    int n = static_cast<int>(arr.size());
    if (n == 0 || k < 0) {
        return {0, -1, -1};
    }

    int left = 0;
    int zeroCount = 0;
    int bestLen = 0;
    int bestStart = -1;
    int bestEnd = -1;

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

        int currentLen = right - left + 1;
        if (currentLen > bestLen) {
            bestLen = currentLen;
            bestStart = left;
            bestEnd = right;
        }
    }

    return {bestLen, bestStart, bestEnd};
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban voi k = 1 (thay toi da 1 so 0)
    {
        std::vector<int> arr = {1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0};
        int k = 1;
        SequenceResult res = findMaxContinuousOnes(arr, k);
        int expectedLen = 7; // Doan [3..9]: 1, 1, 0, 1, 1, 1, 1

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = ";
        printVector(arr);
        std::cout << ", k = " << k << "\n";
        std::cout << "  Output: maxLength = " << res.maxLength
                  << " (range [" << res.startIndex << ".." << res.endIndex << "])\n";
        std::cout << "  Expected: maxLength = " << expectedLen << "\n\n";

        assert(res.maxLength == expectedLen);
        assert(res.startIndex == 3 && res.endIndex == 9);
    }

    // Test 2: Truong hop thay toi da k = 2 so 0
    {
        std::vector<int> arr = {1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0};
        int k = 2;
        SequenceResult res = findMaxContinuousOnes(arr, k);
        int expectedLen = 10; // Doan [0..9]

        std::cout << "Test 2:\n";
        std::cout << "  Input: arr = ";
        printVector(arr);
        std::cout << ", k = " << k << "\n";
        std::cout << "  Output: maxLength = " << res.maxLength
                  << " (range [" << res.startIndex << ".." << res.endIndex << "])\n";
        std::cout << "  Expected: maxLength = " << expectedLen << "\n\n";

        assert(res.maxLength == expectedLen);
        assert(res.startIndex == 0 && res.endIndex == 9);
    }

    // Test 3: Truong hop khong thay so 0 nao (k = 0) va mang toan so 0
    {
        std::vector<int> arr1 = {0, 1, 1, 1, 0, 1, 1, 0};
        SequenceResult res1 = findMaxContinuousOnes(arr1, 0);
        int expected1 = 3;

        std::vector<int> arr2 = {0, 0, 0, 0};
        SequenceResult res2 = findMaxContinuousOnes(arr2, 0);
        int expected2 = 0;

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr1 = ";
        printVector(arr1);
        std::cout << ", k = 0; arr2 = ";
        printVector(arr2);
        std::cout << ", k = 0\n";
        std::cout << "  Output: " << res1.maxLength << ", " << res2.maxLength << "\n";
        std::cout << "  Expected: " << expected1 << ", " << expected2 << "\n\n";

        assert(res1.maxLength == expected1);
        assert(res2.maxLength == expected2);
    }

    // Test 4: Truong hop bien (mang rong, mang 1 phan tu)
    {
        std::vector<int> emptyArr;
        SequenceResult resEmpty = findMaxContinuousOnes(emptyArr, 1);

        std::vector<int> singleZero = {0};
        SequenceResult resSingle = findMaxContinuousOnes(singleZero, 1);

        std::cout << "Test 4:\n";
        std::cout << "  Input: emptyArr = [], k = 1; singleZero = [0], k = 1\n";
        std::cout << "  Output: " << resEmpty.maxLength << ", " << resSingle.maxLength << "\n";
        std::cout << "  Expected: 0, 1\n\n";

        assert(resEmpty.maxLength == 0);
        assert(resSingle.maxLength == 1);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

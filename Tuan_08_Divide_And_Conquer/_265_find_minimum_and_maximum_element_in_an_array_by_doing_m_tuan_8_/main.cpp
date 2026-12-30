#include <iostream>
#include <vector>
#include <cassert>

struct MinMaxPair {
    int minVal;
    int maxVal;
};

// Chia de tri tim Min va Max voi so phep so sanh toi thieu (<= ceil(3n/2) - 2)
MinMaxPair findMinMaxRec(const std::vector<int>& arr, int low, int high, int& comparisons) {
    MinMaxPair res;

    // Truong hop co so 1: doan chi co 1 phan tu (0 phep so sanh)
    if (low == high) {
        res.minVal = arr[low];
        res.maxVal = arr[low];
        return res;
    }

    // Truong hop co so 2: doan co 2 phan tu (chi can 1 phep so sanh)
    if (low + 1 == high) {
        ++comparisons;
        if (arr[low] < arr[high]) {
            res.minVal = arr[low];
            res.maxVal = arr[high];
        } else {
            res.minVal = arr[high];
            res.maxVal = arr[low];
        }
        return res;
    }

    // Chia doi mang thanh 2 nua va giai de quy
    int mid = low + (high - low) / 2;
    MinMaxPair leftPair = findMinMaxRec(arr, low, mid, comparisons);
    MinMaxPair rightPair = findMinMaxRec(arr, mid + 1, high, comparisons);

    // Hop nhat ket qua tu 2 nua (ton them 2 phep so sanh)
    ++comparisons;
    res.minVal = (leftPair.minVal < rightPair.minVal) ? leftPair.minVal : rightPair.minVal;

    ++comparisons;
    res.maxVal = (leftPair.maxVal > rightPair.maxVal) ? leftPair.maxVal : rightPair.maxVal;

    return res;
}

bool findMinMax(const std::vector<int>& arr, int& minVal, int& maxVal, int& comparisons) {
    comparisons = 0;
    if (arr.empty()) {
        return false;
    }
    MinMaxPair res = findMinMaxRec(arr, 0, static_cast<int>(arr.size()) - 1, comparisons);
    minVal = res.minVal;
    maxVal = res.maxVal;
    return true;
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

int main() {
    // Test 1: Mang co ban voi do dai le
    {
        std::vector<int> arr = {7, 2, 9, 3, 1, 6, 7, 8, 4};
        int minVal = 0, maxVal = 0, comps = 0;
        bool ok = findMinMax(arr, minVal, maxVal, comps);
        int n = static_cast<int>(arr.size());
        int upperBound = (3 * n + 1) / 2 - 2;

        std::cout << "Test 1 - Input: ";
        printArray(arr);
        std::cout << " | Output: min=" << minVal << ", max=" << maxVal
                  << ", comparisons=" << comps << " (limit=" << upperBound << ")"
                  << " | Expected: min=1, max=9\n";
        assert(ok);
        assert(minVal == 1 && maxVal == 9);
        assert(comps <= upperBound);
    }

    // Test 2: Truong hop bien (mang rong va mang 1 phan tu)
    {
        std::vector<int> emptyArr;
        int minVal = 0, maxVal = 0, comps = 0;
        bool okEmpty = findMinMax(emptyArr, minVal, maxVal, comps);
        std::cout << "Test 2a - Input: [] | Output: valid=" << (okEmpty ? "true" : "false")
                  << " | Expected: valid=false\n";
        assert(!okEmpty);

        std::vector<int> singleArr = {42};
        bool okSingle = findMinMax(singleArr, minVal, maxVal, comps);
        std::cout << "Test 2b - Input: [42] | Output: min=" << minVal << ", max=" << maxVal
                  << ", comparisons=" << comps << " | Expected: min=42, max=42, comparisons=0\n";
        assert(okSingle && minVal == 42 && maxVal == 42 && comps == 0);
    }

    // Test 3: Mang 2 phan tu va mang chua so am, trung lap
    {
        std::vector<int> twoArr = {10, -5};
        int minVal = 0, maxVal = 0, comps = 0;
        bool okTwo = findMinMax(twoArr, minVal, maxVal, comps);
        std::cout << "Test 3a - Input: [10, -5] | Output: min=" << minVal << ", max=" << maxVal
                  << ", comparisons=" << comps << " | Expected: min=-5, max=10, comparisons=1\n";
        assert(okTwo && minVal == -5 && maxVal == 10 && comps == 1);

        std::vector<int> negArr = {-5, -5, -1, -20, 0, -20, -3, -8};
        bool okNeg = findMinMax(negArr, minVal, maxVal, comps);
        int n = static_cast<int>(negArr.size());
        int upperBound = (3 * n + 1) / 2 - 2;
        std::cout << "Test 3b - Input: ";
        printArray(negArr);
        std::cout << " | Output: min=" << minVal << ", max=" << maxVal
                  << ", comparisons=" << comps << " (limit=" << upperBound << ")"
                  << " | Expected: min=-20, max=0\n";
        assert(okNeg && minVal == -20 && maxVal == 0 && comps <= upperBound);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

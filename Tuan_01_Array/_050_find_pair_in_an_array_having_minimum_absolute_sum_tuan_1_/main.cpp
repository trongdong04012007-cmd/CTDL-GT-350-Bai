#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>
#include <climits>
#include <cstdlib>
#include <cassert>

// Tim cap phan tu co gia tri tuyet doi cua tong nho nhat
// Tra ve true neu tim thay it nhat 2 phan tu, false neu mang co it hon 2 phan tu
bool findMinAbsSumPair(std::vector<int> nums, std::pair<int, int>& bestPair) {
    if (nums.size() < 2) {
        return false;
    }

    // Sap xep mang tang dan de ap dung ky thuat hai con tro
    std::sort(nums.begin(), nums.end());

    int low = 0;
    int high = static_cast<int>(nums.size()) - 1;
    long long minAbsSum = LLONG_MAX;

    while (low < high) {
        long long sum = static_cast<long long>(nums[low]) + nums[high];
        long long absSum = (sum < 0) ? -sum : sum;

        if (absSum < minAbsSum) {
            minAbsSum = absSum;
            bestPair = std::make_pair(nums[low], nums[high]);
        }

        if (sum == 0) {
            // Tong bang 0 la gia tri tuyet doi nho nhat co the dat duoc
            break;
        } else if (sum < 0) {
            ++low;
        } else {
            --high;
        }
    }

    return true;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, bool expectedFound, long long expectedMinAbs) {
    std::pair<int, int> bestPair(0, 0);
    bool found = findMinAbsSumPair(nums, bestPair);

    std::cout << "Test " << testId << " | Input: ";
    printVector(nums);
    if (found) {
        long long actualAbs = static_cast<long long>(bestPair.first) + bestPair.second;
        if (actualAbs < 0) actualAbs = -actualAbs;
        std::cout << " | Output pair: (" << bestPair.first << ", " << bestPair.second
                  << "), |sum|=" << actualAbs << " | Expected |sum|=" << expectedMinAbs << "\n";
        assert(expectedFound == true);
        assert(actualAbs == expectedMinAbs);
    } else {
        std::cout << " | Output: No pair | Expected: No pair\n";
        assert(expectedFound == false);
    }
}

int main() {
    // Test 1: Mang da sap xep gom so am va so duong
    runTest(1, {-6, -5, -3, 0, 2, 4, 9}, true, 1);

    // Test 2: Mang chua sap xep co cap doi nhau (tong = 0)
    runTest(2, {1, -4, 7, 4, -9}, true, 0);

    // Test 3: Tat ca phan tu deu am
    runTest(3, {-10, -7, -3, -1}, true, 4);

    // Test 4: Truong hop bien mang co it hon 2 phan tu
    runTest(4, {42}, false, 0);

    std::cout << "All tests passed!\n";
    return 0;
}

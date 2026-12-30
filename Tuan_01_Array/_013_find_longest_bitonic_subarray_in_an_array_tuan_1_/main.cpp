#include <cassert>
#include <iostream>
#include <vector>

// Tim mang con lien tiep Bitonic dai nhat (tang chat roi giam chat; don dieu cung duoc coi la bitonic)
// Do phuc tap: thoi gian O(n), bo nho phu O(1)
std::vector<int> findLongestBitonicSubarray(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return std::vector<int>();
    }

    int maxLen = 1;
    int bestStart = 0;
    int i = 0;

    while (i + 1 < n) {
        int curStart = i;

        // Pha 1: Mo rong doan tang chat
        while (i + 1 < n && nums[i] < nums[i + 1]) {
            ++i;
        }

        // Pha 2: Mo rong tiep doan giam chat ngay sau do
        while (i + 1 < n && nums[i] > nums[i + 1]) {
            ++i;
        }

        int curLen = i - curStart + 1;
        if (curLen > maxLen) {
            maxLen = curLen;
            bestStart = curStart;
        }

        // Bo qua cac phan tu bang nhau lien tiep de tranh lap vo han
        while (i + 1 < n && nums[i] == nums[i + 1]) {
            ++i;
        }
    }

    return std::vector<int>(nums.begin() + bestStart, nums.begin() + bestStart + maxLen);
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

void runTest(int testId, const std::vector<int>& nums, const std::vector<int>& expected) {
    std::vector<int> result = findLongestBitonicSubarray(nums);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    printVector(result);
    std::cout << " (len = " << result.size() << ")\n";
    std::cout << "  Expected: ";
    printVector(expected);
    std::cout << " (len = " << expected.size() << ")\n\n";

    assert(result == expected);
}

int main() {
    // Test 1: Truong hop kinh dien co dinh bitonic giua mang
    runTest(1, std::vector<int>{3, 5, 8, 4, 5, 9, 10, 8, 5, 3, 4},
               std::vector<int>{4, 5, 9, 10, 8, 5, 3});

    // Test 2: Mang tang chat va giam chat don dieu
    runTest(2, std::vector<int>{1, 2, 3, 4, 5},
               std::vector<int>{1, 2, 3, 4, 5});
    runTest(3, std::vector<int>{9, 7, 5, 3, 1},
               std::vector<int>{9, 7, 5, 3, 1});

    // Test 4: Mang co cac phan tu bang nhau lien tiep
    runTest(4, std::vector<int>{1, 2, 2, 3, 1},
               std::vector<int>{2, 3, 1});

    // Test 5: Mang 1 phan tu va mang rong
    runTest(5, std::vector<int>{10}, std::vector<int>{10});
    runTest(6, std::vector<int>{}, std::vector<int>{});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

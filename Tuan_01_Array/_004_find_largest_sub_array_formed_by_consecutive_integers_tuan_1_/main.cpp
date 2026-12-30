#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cassert>

// Tim mang con lien tiep dai nhat tao thanh tu cac so nguyen lien tiep
// Dieu kien cho doan [i..j] thoa man:
//   1. Tat ca phan tu trong doan deu phan biet (khong trung lap)
//   2. max_val - min_val == j - i
std::vector<int> findLargestConsecutiveSubarray(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return std::vector<int>();
    }

    int bestStart = 0;
    int bestLen = 1;

    for (int i = 0; i < n; ++i) {
        // Cat tia: neu so phan tu con lai khong the vuot qua bestLen thi dung
        if (n - i <= bestLen) {
            break;
        }

        std::unordered_set<int> seen;
        seen.insert(nums[i]);

        int minVal = nums[i];
        int maxVal = nums[i];

        for (int j = i + 1; j < n; ++j) {
            // Neu gap phan tu trung lap, doan [i..j] va moi mo rong ve sau deu khong hop le
            if (seen.find(nums[j]) != seen.end()) {
                break;
            }
            seen.insert(nums[j]);

            minVal = std::min(minVal, nums[j]);
            maxVal = std::max(maxVal, nums[j]);

            // Ep kieu sang long long de tranh tran so khi tru hai so am/duong lon
            long long diff = static_cast<long long>(maxVal) - static_cast<long long>(minVal);
            if (diff == static_cast<long long>(j - i)) {
                int curLen = j - i + 1;
                if (curLen > bestLen) {
                    bestLen = curLen;
                    bestStart = i;
                }
            }
        }
    }

    return std::vector<int>(nums.begin() + bestStart, nums.begin() + bestStart + bestLen);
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

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> result = findLargestConsecutiveSubarray(input);
    std::cout << "Test " << testId << " | Input: ";
    printVector(input);
    std::cout << " | Output: ";
    printVector(result);
    std::cout << " | Expected: ";
    printVector(expected);
    std::cout << "\n";
    assert(result == expected);
}

int main() {
    // Test 1: Truong hop co ban co phan tu trung lap xen ke
    runTest(1, std::vector<int>{2, 0, 2, 1, 4, 3, 1, 0}, std::vector<int>{0, 2, 1, 4, 3});

    // Test 2: Mang chua so am va thu tu hoan vi
    runTest(2, std::vector<int>{5, -1, 1, 0, 2, -2, 8}, std::vector<int>{-1, 1, 0, 2, -2});

    // Test 3: Toan bo mang tao thanh day lien tiep
    runTest(3, std::vector<int>{10, 12, 11, 14, 13}, std::vector<int>{10, 12, 11, 14, 13});

    // Test 4: Truong hop dac biet - tat ca phan tu giong nhau (ket qua dai 1)
    runTest(4, std::vector<int>{4, 4, 4, 4}, std::vector<int>{4});

    // Test 5: Truong hop bien - mang 1 phan tu va mang rong
    runTest(5, std::vector<int>{7}, std::vector<int>{7});
    runTest(6, std::vector<int>{}, std::vector<int>{});

    std::cout << "All tests passed!\n";
    return 0;
}

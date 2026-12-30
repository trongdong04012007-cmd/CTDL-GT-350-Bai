#include <iostream>
#include <vector>
#include <unordered_map>
#include <cassert>

// Dem so luong phan tu phan biet trong moi mang con lien tiep kich thuoc k
std::vector<int> countDistinctInWindow(const std::vector<int>& nums, int k) {
    std::vector<int> result;
    int n = static_cast<int>(nums.size());
    if (k <= 0 || k > n) {
        return result;
    }

    // Bang bam luu tan suat xuat hien cua tung phan tu trong cua so hien tai
    std::unordered_map<int, int> freq;
    for (int i = 0; i < k; ++i) {
        freq[nums[i]]++;
    }
    result.push_back(static_cast<int>(freq.size()));

    // Truot cua so tu chi so k den n - 1
    for (int i = k; i < n; ++i) {
        int outElem = nums[i - k];
        if (--freq[outElem] == 0) {
            freq.erase(outElem);
        }
        freq[nums[i]]++;
        result.push_back(static_cast<int>(freq.size()));
    }

    return result;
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

void runTest(int testId, const std::vector<int>& nums, int k, const std::vector<int>& expected) {
    std::vector<int> actual = countDistinctInWindow(nums, k);
    std::cout << "Test " << testId << " | Input: ";
    printVector(nums);
    std::cout << ", k=" << k << " | Output: ";
    printVector(actual);
    std::cout << " | Expected: ";
    printVector(expected);
    std::cout << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Truong hop co ban
    runTest(1, {2, 1, 2, 3, 2, 1, 4, 5}, 5, {3, 3, 4, 5});

    // Test 2: Cac phan tu giong nhau hoan toan
    runTest(2, {7, 7, 7, 7}, 2, {1, 1, 1});

    // Test 3: Mang chua so am va k bang kich thuoc mang
    runTest(3, {-1, -2, -1, 0, 5}, 5, {4});

    // Test 4: Truong hop bien k lon hon kich thuoc mang
    runTest(4, {1, 2}, 4, {});

    std::cout << "All tests passed!\n";
    return 0;
}

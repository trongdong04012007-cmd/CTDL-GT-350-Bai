#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

struct MinMaxResult {
    bool valid;
    int minVal;
    int maxVal;
};

// Tim Min va Max bang Chia de tri (Tournament) voi so phep so sanh toi thieu (~3n/2 - 2)
MinMaxResult findMinMaxHelper(const std::vector<int>& nums, int left, int right, int& comparisons) {
    // Truong hop 1 phan tu: 0 phep so sanh
    if (left == right) {
        return {true, nums[left], nums[left]};
    }

    // Truong hop 2 phan tu: chi can 1 phep so sanh
    if (right == left + 1) {
        ++comparisons;
        if (nums[left] < nums[right]) {
            return {true, nums[left], nums[right]};
        }
        return {true, nums[right], nums[left]};
    }

    int mid = left + (right - left) / 2;
    MinMaxResult leftRes = findMinMaxHelper(nums, left, mid, comparisons);
    MinMaxResult rightRes = findMinMaxHelper(nums, mid + 1, right, comparisons);

    // Gop ket qua: 2 phep so sanh
    comparisons += 2;
    MinMaxResult res;
    res.valid = true;
    res.minVal = (leftRes.minVal < rightRes.minVal) ? leftRes.minVal : rightRes.minVal;
    res.maxVal = (leftRes.maxVal > rightRes.maxVal) ? leftRes.maxVal : rightRes.maxVal;
    return res;
}

MinMaxResult findMinMax(const std::vector<int>& nums, int& comparisons) {
    comparisons = 0;
    if (nums.empty()) {
        return {false, 0, 0};
    }
    return findMinMaxHelper(nums, 0, static_cast<int>(nums.size()) - 1, comparisons);
}

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, const MinMaxResult& expected) {
    int comparisons = 0;
    MinMaxResult actual = findMinMax(nums, comparisons);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    if (actual.valid) {
        std::cout << "Output: Min = " << actual.minVal << ", Max = " << actual.maxVal
                  << " (comparisons = " << comparisons << ")\n";
    } else {
        std::cout << "Output: Empty array\n";
    }
    if (expected.valid) {
        std::cout << "Expected: Min = " << expected.minVal << ", Max = " << expected.maxVal << "\n\n";
    } else {
        std::cout << "Expected: Empty array\n\n";
    }

    assert(actual.valid == expected.valid);
    if (expected.valid) {
        assert(actual.minVal == expected.minVal);
        assert(actual.maxVal == expected.maxVal);
        int n = static_cast<int>(nums.size());
        if (n >= 4) {
            // So phep so sanh cua Chia de tri luon it hon cach duyet tuan tu (2*(n-1))
            assert(comparisons < 2 * (n - 1));
        }
    }
}

int main() {
    runTest(1, {7, 2, 9, 3, 1, 6, 7, 8, 4}, {true, 1, 9});
    runTest(2, {-10, -3, -50, -1, -20}, {true, -50, -1});
    runTest(3, {42}, {true, 42, 42});
    runTest(4, {5, 5, 5, 5}, {true, 5, 5});
    runTest(5, {}, {false, 0, 0});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

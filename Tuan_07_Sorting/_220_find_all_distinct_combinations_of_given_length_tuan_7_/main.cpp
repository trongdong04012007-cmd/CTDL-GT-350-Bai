#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static void backtrackCombinations(const std::vector<int>& nums,
                                  int k,
                                  int start,
                                  std::vector<int>& current,
                                  std::vector<std::vector<int> >& result) {
    if (static_cast<int>(current.size()) == k) {
        result.push_back(current);
        return;
    }

    int n = static_cast<int>(nums.size());
    int needed = k - static_cast<int>(current.size());

    // Cat tia: chi duyet den vi tri con du phan tu de tao to hop do dai k
    for (int i = start; i <= n - needed; ++i) {
        // Bo qua phan tu trung lap o cung tang de quy de tranh sinh to hop trung
        if (i > start && nums[i] == nums[i - 1]) {
            continue;
        }
        current.push_back(nums[i]);
        backtrackCombinations(nums, k, i + 1, current, result);
        current.pop_back();
    }
}

// Tim tat ca cac to hop phan biet co do dai k tu mang nums (khong lap lai phan tu tai cung vi tri)
std::vector<std::vector<int> > findDistinctCombinations(std::vector<int> nums, int k) {
    std::vector<std::vector<int> > result;
    if (k < 0 || k > static_cast<int>(nums.size())) {
        return result;
    }
    if (k == 0) {
        result.push_back(std::vector<int>());
        return result;
    }

    // Sap xep mang de nhom cac phan tu giong nhau lai canh nhau
    std::sort(nums.begin(), nums.end());
    std::vector<int> current;
    backtrackCombinations(nums, k, 0, current, result);
    return result;
}

static std::string vecToString(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

static std::string vec2DToString(const std::vector<std::vector<int> >& vv) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < vv.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << vecToString(vv[i]);
    }
    oss << "]";
    return oss.str();
}

static void runTest(int testId,
                    const std::vector<int>& nums,
                    int k,
                    const std::vector<std::vector<int> >& expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : nums = " << vecToString(nums) << ", k = " << k << "\n";

    std::vector<std::vector<int> > output = findDistinctCombinations(nums, k);

    std::cout << "  Output  : " << vec2DToString(output) << "\n";
    std::cout << "  Expected: " << vec2DToString(expected) << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: Mang cac phan tu phan biet
    runTest(1,
            {1, 2, 3},
            2,
            {{1, 2}, {1, 3}, {2, 3}});

    // Test 2: Mang chua phan tu trung lap va khong theo thu tu
    runTest(2,
            {1, 2, 1},
            2,
            {{1, 1}, {1, 2}});

    // Test 3: Truong hop bien k = 0 va k > n
    runTest(3,
            {4, 5},
            0,
            {{}});
    runTest(4,
            {4, 5},
            3,
            {});

    // Test 5: Tat ca phan tu giong nhau
    runTest(5,
            {7, 7, 7},
            2,
            {{7, 7}});

    std::cout << "All tests passed!\n";
    return 0;
}

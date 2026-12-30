#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static void backtrackWithRepetition(const std::vector<int>& uniqueNums,
                                    int k,
                                    int start,
                                    std::vector<int>& current,
                                    std::vector<std::vector<int> >& result) {
    if (static_cast<int>(current.size()) == k) {
        result.push_back(current);
        return;
    }

    // Cho phep chon lai phan tu tai vi tri i nen truyen start = i
    for (int i = start; i < static_cast<int>(uniqueNums.size()); ++i) {
        current.push_back(uniqueNums[i]);
        backtrackWithRepetition(uniqueNums, k, i, current, result);
        current.pop_back();
    }
}

// Tim tat ca cac to hop phan biet do dai k cho phep lap lai phan tu
std::vector<std::vector<int> > findCombinationsWithRepetition(std::vector<int> nums, int k) {
    std::vector<std::vector<int> > result;
    if (k < 0) {
        return result;
    }
    if (k == 0) {
        result.push_back(std::vector<int>());
        return result;
    }
    if (nums.empty()) {
        return result;
    }

    // Sap xep va loai bo gia tri trung lap vi moi gia tri da duoc phep lap vo han lan
    std::sort(nums.begin(), nums.end());
    nums.erase(std::unique(nums.begin(), nums.end()), nums.end());

    std::vector<int> current;
    backtrackWithRepetition(nums, k, 0, current, result);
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

    std::vector<std::vector<int> > output = findCombinationsWithRepetition(nums, k);

    std::cout << "  Output  : " << vec2DToString(output) << "\n";
    std::cout << "  Expected: " << vec2DToString(expected) << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: Mang co ban khong trung lap
    runTest(1,
            {1, 2, 3},
            2,
            {{1, 1}, {1, 2}, {1, 3}, {2, 2}, {2, 3}, {3, 3}});

    // Test 2: Mang dau vao chua phan tu trung lap va k > nums.size()
    runTest(2,
            {1, 2, 1},
            3,
            {{1, 1, 1}, {1, 1, 2}, {1, 2, 2}, {2, 2, 2}});

    // Test 3: Truong hop bien mang rong va k = 0
    runTest(3,
            {},
            2,
            {});
    runTest(4,
            {5, 6},
            0,
            {{}});

    std::cout << "All tests passed!\n";
    return 0;
}

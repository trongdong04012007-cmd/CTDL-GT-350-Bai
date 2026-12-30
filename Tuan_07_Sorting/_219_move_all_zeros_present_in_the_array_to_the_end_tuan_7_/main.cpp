#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Di chuyen tat ca phan tu 0 ve cuoi mang tai cho, giu nguyen thu tu tuong doi
void moveZerosToEnd(std::vector<int>& nums) {
    size_t writePos = 0;
    for (size_t i = 0; i < nums.size(); ++i) {
        if (nums[i] != 0) {
            if (i != writePos) {
                std::swap(nums[i], nums[writePos]);
            }
            ++writePos;
        }
    }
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

static void runTest(int testId,
                    std::vector<int> nums,
                    const std::vector<int>& expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : " << vecToString(nums) << "\n";

    moveZerosToEnd(nums);

    std::cout << "  Output  : " << vecToString(nums) << "\n";
    std::cout << "  Expected: " << vecToString(expected) << "\n\n";

    assert(nums == expected);
}

int main() {
    // Test 1: Truong hop co ban xen ke so 0 va so am/duong
    runTest(1, {6, 0, 8, 2, 3, 0, 4, 0, 1}, {6, 8, 2, 3, 4, 1, 0, 0, 0});

    // Test 2: Mang toan so 0
    runTest(2, {0, 0, 0, 0}, {0, 0, 0, 0});

    // Test 3: Mang rong hoac khong co so 0 nao
    runTest(3, {}, {});
    runTest(4, {-3, 5, -1, 9}, {-3, 5, -1, 9});

    // Test 5: Tat ca so 0 nam o dau mang
    runTest(5, {0, 0, -2, 7, 0, 4}, {-2, 7, 4, 0, 0, 0});

    std::cout << "All tests passed!\n";
    return 0;
}

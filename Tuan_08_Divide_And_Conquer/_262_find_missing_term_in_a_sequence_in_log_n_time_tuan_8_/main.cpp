#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim so hang con thieu trong cap so cong trong O(log n)
long long findMissingTerm(const std::vector<long long>& nums) {
    int n = static_cast<int>(nums.size());
    if (n < 2) {
        return 0;
    }

    // Tong so khoang cach giua so dau va so cuoi la n (vi thieu 1 phan tu o giua)
    long long diff = (nums[n - 1] - nums[0]) / n;

    int left = 0;
    int right = n - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Kiem tra khoang trong ngay ben phai mid
        if (mid + 1 < n && nums[mid + 1] - nums[mid] != diff) {
            return nums[mid] + diff;
        }

        // Kiem tra khoang trong ngay ben trai mid
        if (mid - 1 >= 0 && nums[mid] - nums[mid - 1] != diff) {
            return nums[mid - 1] + diff;
        }

        // Neu phan tu tai mid dung voi vi tri chuan trong cap so cong, thieu o ben phai
        if (nums[mid] == nums[0] + static_cast<long long>(mid) * diff) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return 0;
}

void printArray(const std::vector<long long>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<long long>& nums, long long expected) {
    long long actual = findMissingTerm(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "Output: " << actual << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(actual == expected);
}

int main() {
    runTest(1, {5, 7, 9, 11, 15}, 13);
    runTest(2, {1, 4, 7, 13, 16}, 10);
    runTest(3, {20, 15, 5, 0}, 10);
    runTest(4, {-10, -2}, -6);
    runTest(5, {2, 4, 8, 10, 12, 14}, 6);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

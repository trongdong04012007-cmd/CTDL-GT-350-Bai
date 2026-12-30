#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Dem so luong so 1 trong mang nhi phan da sap xep khong giam (0 dung truoc 1)
int countOnes(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return 0;
    }

    int left = 0;
    int right = n - 1;
    int firstOneIndex = -1;

    // Tim vi tri xuat hien dau tien cua so 1 bang tim kiem nhi phan
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (nums[mid] == 1) {
            firstOneIndex = mid;
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    if (firstOneIndex == -1) {
        return 0;
    }
    return n - firstOneIndex;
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

void runTest(int testId, const std::vector<int>& nums, int expected) {
    int actual = countOnes(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "Output: " << actual << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(actual == expected);
}

int main() {
    runTest(1, {0, 0, 0, 0, 1, 1, 1}, 3);
    runTest(2, {1, 1, 1, 1, 1}, 5);
    runTest(3, {0, 0, 0, 0}, 0);
    runTest(4, {}, 0);
    runTest(5, {0, 1}, 1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

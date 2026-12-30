#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim phan tu nho nhat con thieu trong mang khong am da sap xep bang Chia de tri
int findSmallestMissingHelper(const std::vector<int>& nums, int left, int right) {
    // Dieu kien dung: chi so left chinh la gia tri nho nhat con thieu
    if (left > right) {
        return left;
    }

    int mid = left + (right - left) / 2;

    // Neu nums[mid] == mid thi ben trai khong bi thieu so nao, tim o nua phai
    if (nums[mid] == mid) {
        return findSmallestMissingHelper(nums, mid + 1, right);
    }

    // Nguoc lai, phan tu thieu nam o nua trai (bao gom mid)
    return findSmallestMissingHelper(nums, left, mid - 1);
}

int findSmallestMissing(const std::vector<int>& nums) {
    if (nums.empty()) {
        return 0;
    }
    return findSmallestMissingHelper(nums, 0, static_cast<int>(nums.size()) - 1);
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
    int actual = findSmallestMissing(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "Output: " << actual << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(actual == expected);
}

int main() {
    runTest(1, {0, 1, 2, 6, 9, 11, 15}, 3);
    runTest(2, {1, 2, 3, 4, 6, 9, 11, 15}, 0);
    runTest(3, {0, 1, 2, 3, 4, 5, 6}, 7);
    runTest(4, {}, 0);
    runTest(5, {0}, 1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

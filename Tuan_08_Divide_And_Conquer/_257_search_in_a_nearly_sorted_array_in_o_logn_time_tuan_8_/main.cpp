#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim kiem phan tu trong mang gan nhu da sap xep (lech toi da 1 vi tri) trong O(log n)
int searchNearlySorted(const std::vector<int>& nums, int target) {
    if (nums.empty()) {
        return -1;
    }

    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Kiem tra 3 vi tri kha di quanh mid: mid, mid - 1, mid + 1
        if (nums[mid] == target) {
            return mid;
        }
        if (mid - 1 >= left && nums[mid - 1] == target) {
            return mid - 1;
        }
        if (mid + 1 <= right && nums[mid + 1] == target) {
            return mid + 1;
        }

        // Bo qua ca 3 vi tri da kiem tra khi thu hep khong gian tim kiem
        if (nums[mid] > target) {
            right = mid - 2;
        } else {
            left = mid + 2;
        }
    }

    return -1;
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

void runTest(int testId, const std::vector<int>& nums, int target, int expected) {
    int actual = searchNearlySorted(nums, target);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: nums = ";
    printArray(nums);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: " << actual << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(actual == expected);
}

int main() {
    runTest(1, {2, 1, 3, 5, 4, 7, 6, 8, 9}, 5, 3);
    runTest(2, {2, 1, 3, 5, 4, 7, 6, 8, 9}, 1, 1);
    runTest(3, {2, 1, 3, 5, 4, 7, 6, 8, 9}, 10, -1);
    runTest(4, {-5}, -5, 0);
    runTest(5, {}, 4, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

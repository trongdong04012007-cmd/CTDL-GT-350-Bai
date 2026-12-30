#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

// Tim chi so cua mot phan tu cuc dai (peak element) trong mang bang Chia de tri
int findPeakIndex(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n == 0) {
        return -1;
    }

    int left = 0;
    int right = n - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        // Neu phan tu ke ben phai lon hon, chac chan co it nhat mot dinh o nua phai
        if (nums[mid] < nums[mid + 1]) {
            left = mid + 1;
        } else {
            // Nguoc lai, mid hoac phan tu ben trai cua no la dinh
            right = mid;
        }
    }

    return left;
}

bool isPeak(const std::vector<int>& nums, int idx) {
    int n = static_cast<int>(nums.size());
    if (idx < 0 || idx >= n) {
        return false;
    }
    bool leftOk = (idx == 0) || (nums[idx] >= nums[idx - 1]);
    bool rightOk = (idx == n - 1) || (nums[idx] >= nums[idx + 1]);
    return leftOk && rightOk;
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

void runTest(int testId, const std::vector<int>& nums, int expectedIdx) {
    int actualIdx = findPeakIndex(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "Output: index = " << actualIdx;
    if (actualIdx != -1) {
        std::cout << " (value = " << nums[actualIdx] << ")";
    }
    std::cout << "\n";
    std::cout << "Expected: index = " << expectedIdx;
    if (expectedIdx != -1) {
        std::cout << " (value = " << nums[expectedIdx] << ")";
    }
    std::cout << "\n\n";

    assert(actualIdx == expectedIdx);
    if (!nums.empty()) {
        assert(isPeak(nums, actualIdx));
    }
}

int main() {
    runTest(1, {8, 9, 10, 2, 5, 6}, 2);
    runTest(2, {1, 2, 3, 4, 5}, 4);
    runTest(3, {10, 8, 6, 4, 2}, 0);
    runTest(4, {42}, 0);
    runTest(5, {}, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

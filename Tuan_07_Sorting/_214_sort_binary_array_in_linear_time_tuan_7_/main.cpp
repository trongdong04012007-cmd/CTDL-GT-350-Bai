#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Sap xep mang nhi phan (chi gom 0 va 1) trong thoi gian tuyen tinh O(n) va O(1) khong gian
// Su dung phan hoach 1 lan duyet voi chot pivot = 1
void sortBinaryArray(std::vector<int>& nums) {
    int j = 0;
    for (int i = 0; i < (int)nums.size(); ++i) {
        if (nums[i] < 1) {
            std::swap(nums[i], nums[j]);
            ++j;
        }
    }
}

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (size_t i = 0; i < nums.size(); ++i) {
        std::cout << nums[i] << (i + 1 < nums.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang nhi phan xen ke ngau nhien
    {
        std::vector<int> nums = {1, 0, 1, 0, 1, 0, 0, 1};
        std::vector<int> expected = {0, 0, 0, 0, 1, 1, 1, 1};

        std::cout << "Test 1: Input = ";
        printArray(nums);
        sortBinaryArray(nums);
        std::cout << "\nOutput = ";
        printArray(nums);
        std::cout << ", Expected = ";
        printArray(expected);
        std::cout << "\n\n";
        assert(nums == expected);
    }

    // Test 2: Mang giam dan toan 1 roi den 0
    {
        std::vector<int> nums = {1, 1, 1, 0, 0};
        std::vector<int> expected = {0, 0, 1, 1, 1};

        std::cout << "Test 2: Reverse-sorted binary array\n";
        sortBinaryArray(nums);
        std::cout << "Output = ";
        printArray(nums);
        std::cout << ", Expected = ";
        printArray(expected);
        std::cout << "\n\n";
        assert(nums == expected);
    }

    // Test 3: Mang rong, mang 1 phan tu va mang toan 0 hoac toan 1
    {
        std::vector<int> emptyArr;
        sortBinaryArray(emptyArr);
        assert(emptyArr.empty());

        std::vector<int> singleOne(1, 1);
        sortBinaryArray(singleOne);
        assert(singleOne == std::vector<int>(1, 1));

        std::vector<int> allZeros = {0, 0, 0};
        sortBinaryArray(allZeros);
        assert(allZeros == std::vector<int>({0, 0, 0}));

        std::cout << "Test 3: Edge cases (empty, single element, all zeros)\n";
        std::cout << "Output: passed all edge invariants!\n\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}

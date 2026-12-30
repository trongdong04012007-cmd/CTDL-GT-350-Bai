#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Thuat toan Co Ha Lan (Dutch National Flag) - phan hoach 3 duong trong 1 lan duyet
// Chia mang thanh 3 vung: [0..low-1] chua 0, [low..mid-1] chua 1, [high+1..n-1] chua 2
void dutchNationalFlagSort(std::vector<int>& nums) {
    int low = 0;
    int mid = 0;
    int high = (int)nums.size() - 1;

    while (mid <= high) {
        if (nums[mid] == 0) {
            std::swap(nums[low], nums[mid]);
            ++low;
            ++mid;
        } else if (nums[mid] == 1) {
            ++mid;
        } else {
            // nums[mid] == 2: dua ve cuoi mang, khong tang mid vi phan tu moi doi ve chua duoc xet
            std::swap(nums[mid], nums[high]);
            --high;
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
    // Test 1: Mang hon hop gom ca 0, 1 va 2
    {
        std::vector<int> nums = {0, 1, 2, 2, 1, 0, 0, 2, 0, 1, 1, 0};
        std::vector<int> expected = {0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2};

        std::cout << "Test 1: Input = ";
        printArray(nums);
        dutchNationalFlagSort(nums);
        std::cout << "\nOutput = ";
        printArray(nums);
        std::cout << ", Expected = ";
        printArray(expected);
        std::cout << "\n\n";
        assert(nums == expected);
    }

    // Test 2: Mang dao nguoc hoan toan (2 -> 1 -> 0)
    {
        std::vector<int> nums = {2, 2, 1, 1, 0, 0};
        std::vector<int> expected = {0, 0, 1, 1, 2, 2};

        std::cout << "Test 2: Reverse-sorted array\n";
        dutchNationalFlagSort(nums);
        std::cout << "Output = ";
        printArray(nums);
        std::cout << ", Expected = ";
        printArray(expected);
        std::cout << "\n\n";
        assert(nums == expected);
    }

    // Test 3: Truong hop bien (rong, 1 phan tu, thieu gia tri 1)
    {
        std::vector<int> emptyArr;
        dutchNationalFlagSort(emptyArr);
        assert(emptyArr.empty());

        std::vector<int> singleTwo(1, 2);
        dutchNationalFlagSort(singleTwo);
        assert(singleTwo == std::vector<int>(1, 2));

        std::vector<int> onlyZeroTwo = {2, 0, 2, 0, 2};
        std::vector<int> expectedZeroTwo = {0, 0, 2, 2, 2};
        dutchNationalFlagSort(onlyZeroTwo);
        assert(onlyZeroTwo == expectedZeroTwo);

        std::cout << "Test 3: Edge cases (empty, single element, missing 1s)\n";
        std::cout << "Output = ";
        printArray(onlyZeroTwo);
        std::cout << ", Expected = ";
        printArray(expectedZeroTwo);
        std::cout << "\n\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}

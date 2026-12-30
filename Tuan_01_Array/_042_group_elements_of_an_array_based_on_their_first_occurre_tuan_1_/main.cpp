#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// Nhom cac phan tu giong nhau lai theo thu tu xuat hien dau tien
std::vector<int> groupByFirstOccurrence(const std::vector<int>& nums) {
    std::unordered_map<int, int> freq;
    freq.reserve(nums.size());

    // Buoc 1: Dem tan suat xuat hien cua moi phan tu
    for (std::size_t i = 0; i < nums.size(); ++i) {
        ++freq[nums[i]];
    }

    // Buoc 2: Duyet mang goc de giu nguyen thu tu xuat hien dau tien
    std::vector<int> result;
    result.reserve(nums.size());

    for (std::size_t i = 0; i < nums.size(); ++i) {
        std::unordered_map<int, int>::iterator it = freq.find(nums[i]);
        if (it != freq.end() && it->second > 0) {
            int count = it->second;
            for (int k = 0; k < count; ++k) {
                result.push_back(nums[i]);
            }
            // Danh dau da xu ly xong gia tri nay
            it->second = 0;
        }
    }

    return result;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << (i + 1 < arr.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, const std::vector<int>& expected) {
    std::vector<int> output = groupByFirstOccurrence(nums);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printArray(nums);
    std::cout << "\n";
    std::cout << "  Output  : ";
    printArray(output);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printArray(expected);
    std::cout << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban co nhieu phan tu trung lap
    runTest(1, {5, 4, 5, 5, 3, 1, 2, 2, 4}, {5, 5, 5, 4, 4, 3, 1, 2, 2});

    // Test 2: Truong hop bien mang rong
    runTest(2, {}, {});

    // Test 3: Truong hop bien mang co 1 phan tu
    runTest(3, {7}, {7});

    // Test 4: Truong hop co so am va so 0
    runTest(4, {1, -1, 0, -1, 1, 0, 2}, {1, 1, -1, -1, 0, 0, 2});

    std::cout << "All tests passed!\n";
    return 0;
}

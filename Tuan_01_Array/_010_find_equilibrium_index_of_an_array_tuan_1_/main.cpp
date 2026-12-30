#include <cassert>
#include <iostream>
#include <vector>

// Tim tat ca chi so can bang (equilibrium index) trong mang.
// Chi so i la chi so can bang neu tong ben trai i bang tong ben phai i.
std::vector<int> findEquilibriumIndices(const std::vector<int>& nums) {
    std::vector<int> indices;
    long long total_sum = 0;

    int n = static_cast<int>(nums.size());
    for (int i = 0; i < n; ++i) {
        total_sum += nums[i];
    }

    long long left_sum = 0;
    for (int i = 0; i < n; ++i) {
        // Tong ben phai = tong toan mang - tong ben trai - phan tu hien tai
        long long right_sum = total_sum - left_sum - nums[i];
        if (left_sum == right_sum) {
            indices.push_back(i);
        }
        left_sum += nums[i];
    }

    return indices;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int test_id, const std::vector<int>& nums, const std::vector<int>& expected) {
    std::vector<int> res = findEquilibriumIndices(nums);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: nums = ";
    printVector(nums);
    std::cout << "\n";
    std::cout << "  Output: ";
    printVector(res);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(res == expected);
}

int main() {
    // Test 1: Mang co nhieu chi so can bang (bao gom ca hai dau mut)
    std::vector<int> t1 = {0, -3, 5, -4, -2, 3, 1, 0};
    std::vector<int> e1 = {0, 3, 7};
    runTest(1, t1, e1);

    // Test 2: Mang khong co chi so can bang nao
    std::vector<int> t2 = {1, 2, 3};
    std::vector<int> e2;
    runTest(2, t2, e2);

    // Test 3: Mang rong va mang 1 phan tu
    std::vector<int> t3_empty;
    std::vector<int> e3_empty;
    runTest(3, t3_empty, e3_empty);

    std::vector<int> t4_single = {42};
    std::vector<int> e4_single = {0};
    runTest(4, t4_single, e4_single);

    // Test 5: Mang kinh dien co so am va duong
    std::vector<int> t5 = {-7, 1, 5, 2, -4, 3, 0};
    std::vector<int> e5 = {3, 6};
    runTest(5, t5, e5);

    std::cout << "All tests passed!\n";
    return 0;
}

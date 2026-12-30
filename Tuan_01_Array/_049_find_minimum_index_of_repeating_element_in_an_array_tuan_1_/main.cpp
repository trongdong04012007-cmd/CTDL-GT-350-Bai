#include <iostream>
#include <vector>
#include <unordered_set>
#include <cassert>

// Tim chi so nho nhat cua mot phan tu co lap lai trong mang
int findMinIndexOfRepeating(const std::vector<int>& nums) {
    int minIndex = -1;
    std::unordered_set<int> seen;

    // Duyet nguoc tu phai sang trai de cap nhat chi so nho nhat trong mot luot
    for (int i = static_cast<int>(nums.size()) - 1; i >= 0; --i) {
        if (seen.find(nums[i]) != seen.end()) {
            minIndex = i;
        } else {
            seen.insert(nums[i]);
        }
    }

    return minIndex;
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

void runTest(int testId, const std::vector<int>& nums, int expected) {
    int actual = findMinIndexOfRepeating(nums);
    std::cout << "Test " << testId << " | Input: ";
    printVector(nums);
    std::cout << " | Output: " << actual << " | Expected: " << expected << "\n";
    assert(actual == expected);
}

int main() {
    // Test 1: Nhieu phan tu lap lai, gia tri 6 lap lai som nhat tai chi so 1
    runTest(1, {5, 6, 3, 4, 3, 6, 4}, 1);

    // Test 2: Khong co phan tu nao lap lai
    runTest(2, {1, 2, 3, 4, 5, 6}, -1);

    // Test 3: Phan tu am lap lai ngay tai chi so 0
    runTest(3, {-2, 0, -2, 0}, 0);

    // Test 4: Mang rong va mang 1 phan tu
    runTest(4, {}, -1);
    runTest(5, {42}, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Tim khoang cach chi so nho nhat giua hai gia tri x va y trong mang
// Tra ve -1 neu khong tim thay du cap vi tri hop le
int findMinIndexDiff(const std::vector<int>& nums, int x, int y) {
    int n = static_cast<int>(nums.size());
    int xIndex = -1;
    int yIndex = -1;
    int minDiff = INT_MAX;

    for (int i = 0; i < n; ++i) {
        if (nums[i] == x) {
            if (x == y) {
                // Neu x == y, xet khoang cach giua hai lan xuat hien khac nhau
                if (xIndex != -1) {
                    minDiff = std::min(minDiff, i - xIndex);
                }
                xIndex = i;
            } else {
                xIndex = i;
                if (yIndex != -1) {
                    minDiff = std::min(minDiff, i - yIndex);
                }
            }
        } else if (nums[i] == y) {
            yIndex = i;
            if (xIndex != -1) {
                minDiff = std::min(minDiff, i - xIndex);
            }
        }
    }

    return (minDiff == INT_MAX) ? -1 : minDiff;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << (i + 1 < arr.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& nums, int x, int y, int expected) {
    int output = findMinIndexDiff(nums, x, y);
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : nums = ";
    printArray(nums);
    std::cout << ", x = " << x << ", y = " << y << "\n";
    std::cout << "  Output  : " << output << "\n";
    std::cout << "  Expected: " << expected << "\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban, moi phan tu xuat hien nhieu lan
    runTest(1, {1, 3, 5, 4, 8, 2, 4, 3, 6, 5}, 3, 2, 2);

    // Test 2: Truong hop khong tim thay mot trong hai phan tu
    runTest(2, {1, 2, 3, 4}, 2, 9, -1);

    // Test 3: Truong hop dac biet x == y
    runTest(3, {4, 1, 4, 2, 4}, 4, 4, 2);

    // Test 4: Truong hop mang chi co 2 phan tu lien ke (x va y)
    runTest(4, {1, 5}, 1, 5, 1);

    std::cout << "All tests passed!\n";
    return 0;
}

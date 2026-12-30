#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Tim doan con nho nhat [left, right] (chi so 0-based) ma khi sap xep doan nay
// thi toan bo mang se duoc sap xep tang dan. Tra ve {-1, -1} neu mang da sap xep.
std::pair<int, int> findSmallestUnsortedWindow(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n <= 1) {
        return std::make_pair(-1, -1);
    }

    int rightIndex = -1;
    int maxSoFar = INT_MIN;
    // Luot 1 (trai -> phai): tim vi tri cuoi cung co gia tri nho hon max ben trai no
    for (int i = 0; i < n; ++i) {
        if (nums[i] < maxSoFar) {
            rightIndex = i;
        } else {
            maxSoFar = nums[i];
        }
    }

    // Mang da tang dan hoan toan
    if (rightIndex == -1) {
        return std::make_pair(-1, -1);
    }

    int leftIndex = -1;
    int minSoFar = INT_MAX;
    // Luot 2 (phai -> trai): tim vi tri dau tien co gia tri lon hon min ben phai no
    for (int i = n - 1; i >= 0; --i) {
        if (nums[i] > minSoFar) {
            leftIndex = i;
        } else {
            minSoFar = nums[i];
        }
    }

    return std::make_pair(leftIndex, rightIndex);
}

static std::string vecToString(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

static void runTest(int testId,
                    const std::vector<int>& nums,
                    std::pair<int, int> expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : " << vecToString(nums) << "\n";

    std::pair<int, int> output = findSmallestUnsortedWindow(nums);

    std::cout << "  Output  : [" << output.first << ", " << output.second << "]\n";
    std::cout << "  Expected: [" << expected.first << ", " << expected.second << "]\n\n";

    assert(output == expected);

    // Kiem tra tinh dung dan: neu co cua so, sap xep doan [left, right] phai cho mang tang dan
    if (output.first != -1) {
        std::vector<int> check = nums;
        std::sort(check.begin() + output.first, check.begin() + output.second + 1);
        assert(std::is_sorted(check.begin(), check.end()));
    }
}

int main() {
    // Test 1: Truong hop co ban can sap xep doan giua
    runTest(1, {1, 2, 3, 7, 5, 6, 4, 8}, std::make_pair(3, 6));

    // Test 2: Mang da sap xep san (co phan tu trung lap)
    runTest(2, {1, 2, 2, 4, 5}, std::make_pair(-1, -1));

    // Test 3: Mang co phan tu trung lap o bien cua so
    runTest(3, {1, 3, 2, 2, 2}, std::make_pair(1, 4));

    // Test 4: Mang giam dan hoan toan (can sap xep toan bo mang)
    runTest(4, {5, 4, 3, 2, 1}, std::make_pair(0, 4));

    // Test 5: Truong hop bien mang 1 phan tu va mang rong
    runTest(5, {10}, std::make_pair(-1, -1));
    runTest(6, {}, std::make_pair(-1, -1));

    std::cout << "All tests passed!\n";
    return 0;
}

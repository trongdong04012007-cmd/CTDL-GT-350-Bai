#include <iostream>
#include <vector>
#include <cassert>

// Tim phan tu bi trung lap trong mang kich thuoc n chua cac so tu 1 den n-1
// Su dung phep toan XOR: O(n) thoi gian, O(1) khong gian phu, khong lam thay doi mang goc
int findDuplicate(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    if (n <= 1) {
        return -1; // Mang khong du phan tu de co cap trung lap
    }

    int xorAll = 0;

    // Buoc 1: XOR tat ca cac phan tu trong mang
    for (int i = 0; i < n; ++i) {
        xorAll ^= nums[i];
    }

    // Buoc 2: XOR tiep voi cac so tu 1 den n - 1
    // Moi so khong trung se xuat hien 2 lan va tu triet tieu (a ^ a = 0)
    // So bi trung xuat hien 3 lan nen ket qua cuoi cung chinh la so do
    for (int val = 1; val <= n - 1; ++val) {
        xorAll ^= val;
    }

    return xorAll;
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

void runTest(int testId, const std::vector<int>& input, int expected) {
    int result = findDuplicate(input);
    std::cout << "Test " << testId << " | Input: ";
    printVector(input);
    std::cout << " | Output: " << result
              << " | Expected: " << expected << "\n";
    assert(result == expected);
}

int main() {
    // Test 1: Truong hop co ban, phan tu trung lap o cuoi mang
    runTest(1, std::vector<int>{1, 2, 3, 4, 4}, 4);

    // Test 2: Phan tu trung lap o vi tri bat ky (chua sap xep)
    runTest(2, std::vector<int>{5, 3, 1, 4, 2, 3}, 3);

    // Test 3: Truong hop nho nhat co the trung lap (n = 2)
    runTest(3, std::vector<int>{1, 1}, 1);

    // Test 4: Truong hop bien - mang 1 phan tu va mang rong (khong co trung lap)
    runTest(4, std::vector<int>{1}, -1);
    runTest(5, std::vector<int>{}, -1);

    std::cout << "All tests passed!\n";
    return 0;
}

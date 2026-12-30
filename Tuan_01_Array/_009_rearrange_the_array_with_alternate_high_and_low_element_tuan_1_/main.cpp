#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Sap xep lai mang sao cho cac phan tu o vi tri le lon hon hoac bang hai phan tu ke ben:
// arr[0] <= arr[1] >= arr[2] <= arr[3] >= arr[4] ...
void rearrangeAlternateHighLow(std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    // Duyet qua cac vi tri le i = 1, 3, 5, ...
    for (int i = 1; i < n; i += 2) {
        // Neu phan tu ben trai lon hon nums[i] thi hoan doi
        if (nums[i - 1] > nums[i]) {
            std::swap(nums[i - 1], nums[i]);
        }
        // Neu phan tu ben phai ton tai va lon hon nums[i] thi hoan doi
        if (i + 1 < n && nums[i + 1] > nums[i]) {
            std::swap(nums[i + 1], nums[i]);
        }
    }
}

bool isAlternateHighLow(const std::vector<int>& nums) {
    int n = static_cast<int>(nums.size());
    for (int i = 1; i < n; i += 2) {
        if (nums[i] < nums[i - 1]) {
            return false;
        }
        if (i + 1 < n && nums[i] < nums[i + 1]) {
            return false;
        }
    }
    return true;
}

bool isSameMultiset(std::vector<int> a, std::vector<int> b) {
    if (a.size() != b.size()) {
        return false;
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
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

void runTest(int test_id, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> arr = input;
    rearrangeAlternateHighLow(arr);

    std::cout << "Test " << test_id << ":\n";
    std::cout << "  Input: ";
    printVector(input);
    std::cout << "\n";
    std::cout << "  Output: ";
    printVector(arr);
    std::cout << "\n";
    std::cout << "  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(arr == expected);
    assert(isAlternateHighLow(arr));
    assert(isSameMultiset(input, arr));
}

int main() {
    // Test 1: Mang tang dan co ban
    std::vector<int> t1 = {1, 2, 3, 4, 5, 6, 7};
    std::vector<int> e1 = {1, 3, 2, 5, 4, 7, 6};
    runTest(1, t1, e1);

    // Test 2: Mang hon loan co ca gia tri lon nho xen ke
    std::vector<int> t2 = {9, 6, 8, 3, 7};
    std::vector<int> e2 = {6, 9, 3, 8, 7};
    runTest(2, t2, e2);

    // Test 3: Mang rong va mang 1 phan tu
    std::vector<int> t3_empty;
    std::vector<int> e3_empty;
    runTest(3, t3_empty, e3_empty);

    std::vector<int> t4_single = {42};
    std::vector<int> e4_single = {42};
    runTest(4, t4_single, e4_single);

    // Test 5: Mang co so am va gia tri trung lap
    std::vector<int> t5 = {-3, 0, -3, 2, 2, 5};
    std::vector<int> e5 = {-3, 0, -3, 2, 2, 5};
    runTest(5, t5, e5);

    std::cout << "All tests passed!\n";
    return 0;
}

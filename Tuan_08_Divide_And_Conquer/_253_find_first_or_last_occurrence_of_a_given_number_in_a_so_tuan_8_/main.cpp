#include <cassert>
#include <iostream>
#include <vector>

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (int i = 0; i < (int)arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < (int)arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Ham dung chung tim vi tri xuat hien dau tien (findFirst = true) hoac cuoi cung (findFirst = false)
int findOccurrence(const std::vector<int>& arr, int target, bool findFirst) {
    int low = 0;
    int high = (int)arr.size() - 1;
    int result = -1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            result = mid;
            // Neu tim dau tien thi tiep tuc tim ve ben trai; neu tim cuoi cung thi tim ve ben phai
            if (findFirst) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else if (arr[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return result;
}

int findFirstOccurrence(const std::vector<int>& arr, int target) {
    return findOccurrence(arr, target, true);
}

int findLastOccurrence(const std::vector<int>& arr, int target) {
    return findOccurrence(arr, target, false);
}

void runTest(int testId, const std::vector<int>& arr, int target, int expectedFirst, int expectedLast) {
    int first = findFirstOccurrence(arr, target);
    int last = findLastOccurrence(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output: first = " << first << ", last = " << last << "\n";
    std::cout << "Expected: first = " << expectedFirst << ", last = " << expectedLast << "\n\n";

    assert(first == expectedFirst);
    assert(last == expectedLast);
}

int main() {
    // Test 1: Mang co nhieu gia tri trung lap
    std::vector<int> a1 = {2, 5, 5, 5, 6, 6, 8, 9, 9, 9};
    runTest(1, a1, 5, 1, 3);
    runTest(2, a1, 9, 7, 9);

    // Test 3: Phan tu xuat hien dung 1 lan
    runTest(3, a1, 8, 6, 6);

    // Test 4: Phan tu khong ton tai trong mang co so am
    std::vector<int> a4 = {-5, -5, -2, 0, 3, 3};
    runTest(4, a4, 1, -1, -1);

    // Test 5: Mang tat ca phan tu giong nhau
    std::vector<int> a5 = {4, 4, 4, 4};
    runTest(5, a5, 4, 0, 3);

    // Test 6: Mang rong va mang 1 phan tu
    std::vector<int> a6 = {};
    runTest(6, a6, 5, -1, -1);

    std::vector<int> a7 = {10};
    runTest(7, a7, 10, 0, 0);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

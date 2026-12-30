#include <cassert>
#include <iostream>
#include <vector>

// In mang ra man hinh theo dinh dang [a, b, c]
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

// Tim kiem nhi phan phien ban lap (Iterative)
int binarySearchIterative(const std::vector<int>& arr, int target) {
    int left = 0;
    int right = (int)arr.size() - 1;

    while (left <= right) {
        // Tranh tran so khi cong left + right
        int mid = left + (right - left) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

// Ham ho tro tim kiem nhi phan de quy (Recursive)
int binarySearchRecursiveHelper(const std::vector<int>& arr, int left, int right, int target) {
    if (left > right) {
        return -1;
    }

    int mid = left + (right - left) / 2;
    if (arr[mid] == target) {
        return mid;
    }
    if (arr[mid] < target) {
        return binarySearchRecursiveHelper(arr, mid + 1, right, target);
    }
    return binarySearchRecursiveHelper(arr, left, mid - 1, target);
}

int binarySearchRecursive(const std::vector<int>& arr, int target) {
    if (arr.empty()) {
        return -1;
    }
    return binarySearchRecursiveHelper(arr, 0, (int)arr.size() - 1, target);
}

void runTest(int testId, const std::vector<int>& arr, int target, int expected) {
    int outIter = binarySearchIterative(arr, target);
    int outRec = binarySearchRecursive(arr, target);

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: arr = ";
    printArray(arr);
    std::cout << ", target = " << target << "\n";
    std::cout << "Output (Iterative): " << outIter << ", (Recursive): " << outRec << "\n";
    std::cout << "Expected: " << expected << "\n\n";

    assert(outIter == expected);
    assert(outRec == expected);
}

int main() {
    // Test 1: Truong hop co ban, phan tu nam giua mang
    std::vector<int> a1 = {2, 3, 5, 7, 9};
    runTest(1, a1, 7, 3);

    // Test 2: Mang co so am va khong tim thay phan tu
    std::vector<int> a2 = {-10, -3, 0, 4, 8, 15};
    runTest(2, a2, 5, -1);

    // Test 3: Mang rong
    std::vector<int> a3 = {};
    runTest(3, a3, 1, -1);

    // Test 4: Mang 1 phan tu (tim thay va khong tim thay)
    std::vector<int> a4 = {42};
    runTest(4, a4, 42, 0);
    runTest(5, a4, 10, -1);

    // Test 6: Phan tu o hai dau bien cua mang
    std::vector<int> a6 = {1, 4, 6, 8, 12, 20};
    runTest(6, a6, 1, 0);
    runTest(7, a6, 20, 5);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

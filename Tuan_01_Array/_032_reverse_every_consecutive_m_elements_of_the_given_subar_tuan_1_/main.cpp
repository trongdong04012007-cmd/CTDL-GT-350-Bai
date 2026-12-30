#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Dao nguoc doan con [left, right] cua mang
void reverseRange(std::vector<int>& arr, int left, int right) {
    while (left < right) {
        std::swap(arr[left], arr[right]);
        ++left;
        --right;
    }
}

// Dao nguoc moi nhom m phan tu lien tiep trong mang con [beg, end]
// Nhom du cuoi cung co it hon m phan tu duoc giu nguyen thu tu
void reverseEveryConsecutiveM(std::vector<int>& arr, int beg, int end, int m) {
    int n = static_cast<int>(arr.size());
    if (n == 0 || m <= 1) {
        return;
    }

    int leftBound = std::max(0, beg);
    int rightBound = std::min(n - 1, end);
    if (leftBound >= rightBound || m > rightBound - leftBound + 1) {
        return;
    }

    for (int i = leftBound; i <= rightBound; i += m) {
        if (i + m - 1 <= rightBound) {
            reverseRange(arr, i, i + m - 1);
        }
    }
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang con co phan du it hon m phan tu o cuoi
    {
        std::vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        std::vector<int> inputCopy = arr;
        int beg = 1, end = 8, m = 3;
        std::vector<int> expected = {1, 4, 3, 2, 7, 6, 5, 8, 9, 10};
        reverseEveryConsecutiveM(arr, beg, end, m);

        std::cout << "Test 1\nInput: arr = ";
        printVector(inputCopy);
        std::cout << ", beg = " << beg << ", end = " << end << ", m = " << m << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 2: Do dai mang con chia het cho m
    {
        std::vector<int> arr = {1, 2, 3, 4, 5, 6, 7, 8};
        std::vector<int> inputCopy = arr;
        int beg = 0, end = 7, m = 4;
        std::vector<int> expected = {4, 3, 2, 1, 8, 7, 6, 5};
        reverseEveryConsecutiveM(arr, beg, end, m);

        std::cout << "Test 2\nInput: arr = ";
        printVector(inputCopy);
        std::cout << ", beg = " << beg << ", end = " << end << ", m = " << m << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 3: Truong hop bien (m > do dai mang con, m = 1, va beg == end)
    {
        std::vector<int> arr = {10, 20, 30, 40};
        std::vector<int> expected = {10, 20, 30, 40};
        reverseEveryConsecutiveM(arr, 1, 2, 5);

        std::cout << "Test 3\nInput: arr = [10, 20, 30, 40], beg = 1, end = 2, m = 5\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);

        reverseEveryConsecutiveM(arr, 0, 3, 1);
        assert(arr == expected);

        reverseEveryConsecutiveM(arr, 2, 2, 1);
        assert(arr == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

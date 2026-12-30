#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Tach cac so am ve dau mang va cac so khong am (>= 0) ve cuoi mang trong O(n) thoi gian, O(1) khong gian
// Su dung tu tuong phan hoach Lomuto cua Quicksort voi chot (pivot) bang 0
void segregateNegativesAndPositives(std::vector<int>& arr) {
    int pIndex = 0;
    for (int i = 0; i < (int)arr.size(); ++i) {
        if (arr[i] < 0) {
            if (i != pIndex) {
                std::swap(arr[i], arr[pIndex]);
            }
            ++pIndex;
        }
    }
}

bool isValidSegregation(const std::vector<int>& original, const std::vector<int>& result) {
    if (original.size() != result.size()) {
        return false;
    }
    // Kiem tra tat ca so am dung truoc tat ca so >= 0
    bool seenNonNegative = false;
    for (size_t i = 0; i < result.size(); ++i) {
        if (result[i] >= 0) {
            seenNonNegative = true;
        } else if (seenNonNegative) {
            return false;
        }
    }
    // Kiem tra bao toan tap phan tu
    std::vector<int> a = original;
    std::vector<int> b = result;
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> output = input;
    segregateNegativesAndPositives(output);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
    assert(isValidSegregation(input, output));
}

int main() {
    runTest(1, {9, -3, 5, -2, -8, -6, 1, 3}, {-3, -2, -8, -6, 5, 9, 1, 3});
    runTest(2, {}, {});
    runTest(3, {1, 2, 3}, {1, 2, 3});
    runTest(4, {0, -1, 4, -2, 0}, {-1, -2, 4, 0, 0});

    std::cout << "All tests passed!\n";
    return 0;
}

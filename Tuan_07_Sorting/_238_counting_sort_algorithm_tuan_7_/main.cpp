#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Thuat toan Counting Sort on dinh (Stable Counting Sort) ho tro ca so am
void countingSort(std::vector<int>& arr) {
    if (arr.size() <= 1) {
        return;
    }

    // Tim gia tri nho nhat va lon nhat de xac dinh mien gia tri
    int minVal = arr[0];
    int maxVal = arr[0];
    for (size_t i = 1; i < arr.size(); ++i) {
        if (arr[i] < minVal) {
            minVal = arr[i];
        }
        if (arr[i] > maxVal) {
            maxVal = arr[i];
        }
    }

    int range = maxVal - minVal + 1;
    std::vector<int> count(range, 0);

    // Buoc 1: Dem tan suat xuat hien cua moi phan tu (dich chi so theo minVal)
    for (size_t i = 0; i < arr.size(); ++i) {
        count[arr[i] - minVal] += 1;
    }

    // Buoc 2: Tinh mang tong tien to (prefix sum) de xac dinh vi tri ket thuc
    for (int i = 1; i < range; ++i) {
        count[i] += count[i - 1];
    }

    // Buoc 3: Duyet nguoc tu cuoi mang de dam bao tinh on dinh (stability)
    std::vector<int> output(arr.size());
    for (int i = (int)arr.size() - 1; i >= 0; --i) {
        int idx = arr[i] - minVal;
        count[idx] -= 1;
        output[count[idx]] = arr[i];
    }

    arr.swap(output);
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
    countingSort(output);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : ";
    printVector(input);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
}

int main() {
    runTest(1, {4, 2, 10, 10, 1, 4, 2, 1, 10}, {1, 1, 2, 2, 4, 4, 10, 10, 10});
    runTest(2, {}, {});
    runTest(3, {5}, {5});
    runTest(4, {-5, -10, 0, -3, 8, 5, -1, 10}, {-10, -5, -3, -1, 0, 5, 8, 10});

    std::cout << "All tests passed!\n";
    return 0;
}

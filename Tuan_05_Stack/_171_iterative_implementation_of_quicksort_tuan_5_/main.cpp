#include <algorithm>
#include <cassert>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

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

// Ham phan hoach Lomuto dua chot (pivot) ve dung vi tri cuoi cung
int partitionLomuto(std::vector<int>& arr, int low, int high) {
    // Chon phan tu giua lam chot va dua ve cuoi de giam nguy co xau nhat
    int mid = low + (high - low) / 2;
    std::swap(arr[mid], arr[high]);

    int pivot = arr[high];
    int pIndex = low;
    for (int i = low; i < high; ++i) {
        if (arr[i] <= pivot) {
            std::swap(arr[i], arr[pIndex]);
            ++pIndex;
        }
    }
    std::swap(arr[pIndex], arr[high]);
    return pIndex;
}

// Cai dat Quicksort khu de quy bang Stack
void iterativeQuicksort(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return;
    }

    std::stack<std::pair<int, int> > st;
    st.push(std::make_pair(0, n - 1));

    while (!st.empty()) {
        int low = st.top().first;
        int high = st.top().second;
        st.pop();

        if (low >= high) {
            continue;
        }

        int pivotIdx = partitionLomuto(arr, low, high);

        int leftLow = low;
        int leftHigh = pivotIdx - 1;
        int rightLow = pivotIdx + 1;
        int rightHigh = high;

        // Day doan lon hon vao stack truoc de doan nho hon duoc xu ly truoc,
        // giup gioi han chieu sau stack o muc O(log N)
        int leftSize = leftHigh - leftLow;
        int rightSize = rightHigh - rightLow;

        if (leftSize > rightSize) {
            if (leftLow < leftHigh) {
                st.push(std::make_pair(leftLow, leftHigh));
            }
            if (rightLow < rightHigh) {
                st.push(std::make_pair(rightLow, rightHigh));
            }
        } else {
            if (rightLow < rightHigh) {
                st.push(std::make_pair(rightLow, rightHigh));
            }
            if (leftLow < leftHigh) {
                st.push(std::make_pair(leftLow, leftHigh));
            }
        }
    }
}

void runTest(int testId, const std::vector<int>& input) {
    std::vector<int> output = input;
    std::vector<int> expected = input;
    std::sort(expected.begin(), expected.end());

    iterativeQuicksort(output);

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
    // Test 1: Mang hon hop co so am va gia tri trung lap
    runTest(1, {6, -3, 5, 1, 9, -8, 2, 5, 0});

    // Test 2: Mang sap xep nguoc
    runTest(2, {10, 9, 8, 7, 6, 5, 4, 3, 2, 1});

    // Test 3: Truong hop bien (rong, 1 phan tu, tat ca giong nhau)
    runTest(3, {});
    runTest(4, {42});
    runTest(5, {3, 3, 3, 3, 3});

    std::cout << "All tests passed!\n";
    return 0;
}

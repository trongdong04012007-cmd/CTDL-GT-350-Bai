#include <iostream>
#include <vector>
#include <utility>
#include <cassert>

// Chia de tri dem tan suat tung phan tu khac nhau trong mang da sap xep
void countFrequencyRec(const std::vector<int>& arr, int low, int high,
                       std::vector<std::pair<int, int> >& freq) {
    if (low > high) {
        return;
    }

    // Neu tat ca phan tu trong doan [low..high] deu giong nhau thi tinh ngay do dai doan
    if (arr[low] == arr[high]) {
        int count = high - low + 1;
        if (!freq.empty() && freq.back().first == arr[low]) {
            freq.back().second += count;
        } else {
            freq.push_back(std::make_pair(arr[low], count));
        }
        return;
    }

    // Nguoc lai, chia doi doan va de quy nua trai truoc, nua phai sau de giu thu tu tang dan
    int mid = low + (high - low) / 2;
    countFrequencyRec(arr, low, mid, freq);
    countFrequencyRec(arr, mid + 1, high, freq);
}

std::vector<std::pair<int, int> > findFrequencies(const std::vector<int>& arr) {
    std::vector<std::pair<int, int> > freq;
    if (!arr.empty()) {
        countFrequencyRec(arr, 0, static_cast<int>(arr.size()) - 1, freq);
    }
    return freq;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void printFreq(const std::vector<std::pair<int, int> >& freq) {
    std::cout << "{";
    for (size_t i = 0; i < freq.size(); ++i) {
        std::cout << freq[i].first << ":" << freq[i].second;
        if (i + 1 < freq.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "}";
}

int main() {
    // Test 1: Mang co ban chua nhieu phan tu trung lap
    {
        std::vector<int> arr = {2, 2, 2, 4, 4, 4, 5, 5, 6, 8, 8, 9};
        std::vector<std::pair<int, int> > out = findFrequencies(arr);
        std::vector<std::pair<int, int> > expected = {
            {2, 3}, {4, 3}, {5, 2}, {6, 1}, {8, 2}, {9, 1}
        };
        std::cout << "Test 1 - Input: ";
        printArray(arr);
        std::cout << " | Output: ";
        printFreq(out);
        std::cout << " | Expected: ";
        printFreq(expected);
        std::cout << "\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien (mang rong, 1 phan tu, toan phan tu giong nhau)
    {
        std::vector<int> emptyArr;
        std::vector<std::pair<int, int> > outEmpty = findFrequencies(emptyArr);
        std::cout << "Test 2a - Input: [] | Output: ";
        printFreq(outEmpty);
        std::cout << " | Expected: {}\n";
        assert(outEmpty.empty());

        std::vector<int> sameArr = {3, 3, 3, 3, 3};
        std::vector<std::pair<int, int> > outSame = findFrequencies(sameArr);
        std::vector<std::pair<int, int> > expectedSame = {{3, 5}};
        std::cout << "Test 2b - Input: [3, 3, 3, 3, 3] | Output: ";
        printFreq(outSame);
        std::cout << " | Expected: {3:5}\n";
        assert(outSame == expectedSame);
    }

    // Test 3: Mang co so am, so 0 va mang cac phan tu phan biet hoan toan
    {
        std::vector<int> negArr = {-5, -5, -1, 0, 0, 0, 10};
        std::vector<std::pair<int, int> > outNeg = findFrequencies(negArr);
        std::vector<std::pair<int, int> > expectedNeg = {
            {-5, 2}, {-1, 1}, {0, 3}, {10, 1}
        };
        std::cout << "Test 3a - Input: ";
        printArray(negArr);
        std::cout << " | Output: ";
        printFreq(outNeg);
        std::cout << " | Expected: ";
        printFreq(expectedNeg);
        std::cout << "\n";
        assert(outNeg == expectedNeg);

        std::vector<int> distinctArr = {1, 2, 3, 4, 5};
        std::vector<std::pair<int, int> > outDistinct = findFrequencies(distinctArr);
        std::vector<std::pair<int, int> > expectedDistinct = {
            {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}
        };
        std::cout << "Test 3b - Input: ";
        printArray(distinctArr);
        std::cout << " | Output: ";
        printFreq(outDistinct);
        std::cout << " | Expected: ";
        printFreq(expectedDistinct);
        std::cout << "\n";
        assert(outDistinct == expectedDistinct);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

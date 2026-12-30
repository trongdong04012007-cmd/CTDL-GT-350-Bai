#include <iostream>
#include <vector>
#include <map>
#include <cassert>

// Sap xep mang first theo thu tu cac phan tu dinh nghia trong mang second
// Cac phan tu khong co trong second se xep o cuoi theo thu tu tang dan
std::vector<int> sortBySecondArrayOrder(const std::vector<int>& first, const std::vector<int>& second) {
    if (first.empty()) {
        return std::vector<int>();
    }

    // Dem tan suat tung phan tu trong first bang std::map (luu khoa theo thu tu tang dan)
    std::map<int, int> freq;
    for (size_t i = 0; i < first.size(); ++i) {
        freq[first[i]] += 1;
    }

    std::vector<int> result;
    result.reserve(first.size());

    // Uu tien dua cac phan tu xuat hien trong second vao ket qua theo dung thu tu
    for (size_t i = 0; i < second.size(); ++i) {
        std::map<int, int>::iterator it = freq.find(second[i]);
        if (it != freq.end()) {
            for (int c = 0; c < it->second; ++c) {
                result.push_back(it->first);
            }
            // Xoa khoi map de tranh lap lai neu second co phan tu trung
            freq.erase(it);
        }
    }

    // Cac phan tu con lai trong map da duoc sap xep tang dan san
    for (std::map<int, int>::const_iterator it = freq.begin(); it != freq.end(); ++it) {
        for (int c = 0; c < it->second; ++c) {
            result.push_back(it->first);
        }
    }

    return result;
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

void runTest(int testId,
             const std::vector<int>& first,
             const std::vector<int>& second,
             const std::vector<int>& expected) {
    std::vector<int> output = sortBySecondArrayOrder(first, second);

    std::cout << "Test " << testId << "\n";
    std::cout << "  First   : ";
    printVector(first);
    std::cout << "\n  Second  : ";
    printVector(second);
    std::cout << "\n  Output  : ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n";

    assert(output == expected);
}

int main() {
    runTest(1,
            {5, 8, 9, 3, 5, 7, 1, 3, 4, 9, 3, 5, 1, 8, 4},
            {3, 5, 7, 2},
            {3, 3, 3, 5, 5, 5, 7, 1, 1, 4, 4, 8, 8, 9, 9});
    runTest(2, {}, {1, 2}, {});
    runTest(3, {4, -1, 3, -1, 2}, {}, {-1, -1, 2, 3, 4});
    runTest(4, {-3, 10, 0, -3, 5, 10}, {10, -3, 10}, {10, 10, -3, -3, 0, 5});

    std::cout << "All tests passed!\n";
    return 0;
}

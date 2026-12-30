#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tim tat ca cac cap phan tu duy nhat (a, b) voi a <= b sao cho |a - b| == k
// Su dung sap xep tai cho + hai con tro de dat do phuc tap khong gian phu O(1)
std::vector<std::pair<int, int> > findPairsWithDifference(std::vector<int> arr, int k) {
    std::vector<std::pair<int, int> > result;
    int n = static_cast<int>(arr.size());
    if (n < 2 || k < 0) {
        return result;
    }

    // Sap xep mang tai cho theo thu tu tang dan
    std::sort(arr.begin(), arr.end());

    int i = 0;
    int j = 1;
    long long target = static_cast<long long>(k);

    while (i < n && j < n) {
        if (i == j) {
            ++j;
            continue;
        }

        long long diff = static_cast<long long>(arr[j]) - static_cast<long long>(arr[i]);
        if (diff == target) {
            result.push_back(std::make_pair(arr[i], arr[j]));
            int valI = arr[i];
            int valJ = arr[j];
            // Bo qua cac phan tu trung lap de khong in trung cap
            while (i < n && arr[i] == valI) {
                ++i;
            }
            while (j < n && arr[j] == valJ) {
                ++j;
            }
        } else if (diff < target) {
            ++j;
        } else {
            ++i;
        }
    }

    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void printPairs(const std::vector<std::pair<int, int> >& pairs) {
    std::cout << "[";
    for (size_t i = 0; i < pairs.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "(" << pairs[i].first << ", " << pairs[i].second << ")";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang chua sap xep co phan tu trung lap
    {
        std::vector<int> arr = {1, 5, 2, 2, 2, 5, 5, 4};
        int k = 3;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(1, 4),
            std::make_pair(2, 5)
        };
        std::vector<std::pair<int, int> > output = findPairsWithDifference(arr, k);

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: "; printPairs(output); std::cout << "\n";
        std::cout << "  Expected: "; printPairs(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Truong hop k = 0 (dem cac cap gia tri trung nhau)
    {
        std::vector<int> arr = {3, 1, 3, 5, 5, 5, 2};
        int k = 0;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(3, 3),
            std::make_pair(5, 5)
        };
        std::vector<std::pair<int, int> > output = findPairsWithDifference(arr, k);

        std::cout << "Test 2:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: "; printPairs(output); std::cout << "\n";
        std::cout << "  Expected: "; printPairs(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Mang co so am va truong hop bien (mang 1 phan tu / rong)
    {
        std::vector<int> arr = {-4, -1, 0, 2, -4, 3};
        int k = 3;
        std::vector<std::pair<int, int> > expected = {
            std::make_pair(-4, -1),
            std::make_pair(-1, 2),
            std::make_pair(0, 3)
        };
        std::vector<std::pair<int, int> > output = findPairsWithDifference(arr, k);

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << ", k = " << k << "\n";
        std::cout << "  Output: "; printPairs(output); std::cout << "\n";
        std::cout << "  Expected: "; printPairs(expected); std::cout << "\n";
        assert(output == expected);

        std::vector<int> single = {42};
        assert(findPairsWithDifference(single, 0).empty());
        std::vector<int> emptyArr;
        assert(findPairsWithDifference(emptyArr, 1).empty());
    }

    std::cout << "All tests passed!\n";
    return 0;
}

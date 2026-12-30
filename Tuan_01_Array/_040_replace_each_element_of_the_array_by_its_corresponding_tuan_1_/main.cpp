#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// Thay the moi phan tu trong mang bang thu hang (rank bat dau tu 1) tuong ung
// Cac phan tu bang nhau nhan cung mot thu hang (dense ranking)
std::vector<int> replaceWithRank(std::vector<int> arr) {
    if (arr.empty()) {
        return arr;
    }

    // Tao ban sao da sap xep tang dan de xac dinh thu hang
    std::vector<int> sortedArr = arr;
    std::sort(sortedArr.begin(), sortedArr.end());

    // Anh xa moi gia tri duy nhat sang thu hang bat dau tu 1
    std::unordered_map<int, int> rankMap;
    rankMap.reserve(sortedArr.size());

    int rank = 1;
    for (size_t i = 0; i < sortedArr.size(); ++i) {
        if (i == 0 || sortedArr[i] != sortedArr[i - 1]) {
            rankMap[sortedArr[i]] = rank;
            ++rank;
        }
    }

    // Thay the tung phan tu trong mang bang thu hang tuong ung
    for (size_t i = 0; i < arr.size(); ++i) {
        arr[i] = rankMap[arr[i]];
    }

    return arr;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co cac gia tri phan biet
    {
        std::vector<int> arr = {10, 8, 15, 12, 6, 20, 1};
        std::vector<int> expected = {4, 3, 6, 5, 2, 7, 1};
        std::vector<int> output = replaceWithRank(arr);

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Truong hop bien (mang rong va mang 1 phan tu)
    {
        std::vector<int> emptyArr;
        std::vector<int> expectedEmpty;
        std::vector<int> outputEmpty = replaceWithRank(emptyArr);

        std::vector<int> singleArr = {-42};
        std::vector<int> expectedSingle = {1};
        std::vector<int> outputSingle = replaceWithRank(singleArr);

        std::cout << "Test 2:\n";
        std::cout << "  Input: [] and [-42]\n";
        std::cout << "  Output: "; printVector(outputEmpty);
        std::cout << " and "; printVector(outputSingle); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expectedEmpty);
        std::cout << " and "; printVector(expectedSingle); std::cout << "\n";
        assert(outputEmpty == expectedEmpty);
        assert(outputSingle == expectedSingle);
    }

    // Test 3: Mang co gia tri trung lap va so am
    {
        std::vector<int> arr = {37, -12, 28, -12, 100, 56, 80, -30, 28};
        // Cac gia tri duy nhat tang dan: -30(1), -12(2), 28(3), 37(4), 56(5), 80(6), 100(7)
        std::vector<int> expected = {4, 2, 3, 2, 7, 5, 6, 1, 3};
        std::vector<int> output = replaceWithRank(arr);

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printVector(output); std::cout << "\n";
        std::cout << "  Expected: "; printVector(expected); std::cout << "\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

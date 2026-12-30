#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// De quy quay lui theo mo hinh Include/Exclude (0/1 Knapsack) de sinh cac to hop phan biet do dai k
void findCombinationsHelper(const std::vector<int>& arr, int idx, int k,
                            std::vector<int>& current,
                            std::vector<std::vector<int> >& result) {
    if (k == 0) {
        result.push_back(current);
        return;
    }

    int n = static_cast<int>(arr.size());
    if (idx >= n || n - idx < k) {
        return;
    }

    // Truong hop 1: Chon (Include) phan tu arr[idx]
    current.push_back(arr[idx]);
    findCombinationsHelper(arr, idx + 1, k - 1, current, result);
    current.pop_back();

    // Truong hop 2: Bo qua (Exclude) phan tu arr[idx] va cac phan tu trung lap lien ke
    while (idx + 1 < n && arr[idx] == arr[idx + 1]) {
        ++idx;
    }
    findCombinationsHelper(arr, idx + 1, k, current, result);
}

std::vector<std::vector<int> > findDistinctCombinations(std::vector<int> arr, int k) {
    std::vector<std::vector<int> > result;
    if (k < 0 || k > static_cast<int>(arr.size())) {
        return result;
    }

    // Sap xep mang de gom cac phan tu trung lap lai canh nhau
    std::sort(arr.begin(), arr.end());
    std::vector<int> current;
    findCombinationsHelper(arr, 0, k, current, result);
    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << v[i];
    }
    std::cout << "]";
}

void printCombinations(const std::vector<std::vector<int> >& combs) {
    std::cout << "[";
    for (size_t i = 0; i < combs.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        printVector(combs[i]);
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co phan tu trung lap
    {
        std::vector<int> arr = {1, 2, 1};
        int k = 2;
        std::vector<std::vector<int> > out = findDistinctCombinations(arr, k);
        std::vector<std::vector<int> > expected = {
            {1, 1},
            {1, 2}
        };

        std::cout << "Test 1 | Input: ";
        printVector(arr);
        std::cout << ", k = " << k << " | Output: ";
        printCombinations(out);
        std::cout << " | Expected: ";
        printCombinations(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 2: Mang cac phan tu phan biet
    {
        std::vector<int> arr = {4, 1, 3, 2};
        int k = 2;
        std::vector<std::vector<int> > out = findDistinctCombinations(arr, k);
        std::vector<std::vector<int> > expected = {
            {1, 2},
            {1, 3},
            {1, 4},
            {2, 3},
            {2, 4},
            {3, 4}
        };

        std::cout << "Test 2 | Input: ";
        printVector(arr);
        std::cout << ", k = " << k << " | Output: ";
        printCombinations(out);
        std::cout << " | Expected: ";
        printCombinations(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 3: Truong hop bien (k = 0 va k > n)
    {
        std::vector<int> arr = {2, 2, 2};
        std::vector<std::vector<int> > out0 = findDistinctCombinations(arr, 0);
        std::vector<std::vector<int> > expected0(1, std::vector<int>());

        std::cout << "Test 3a | Input: ";
        printVector(arr);
        std::cout << ", k = 0 | Output: ";
        printCombinations(out0);
        std::cout << " | Expected: ";
        printCombinations(expected0);
        std::cout << "\n";
        assert(out0 == expected0);

        std::vector<std::vector<int> > outLarge = findDistinctCombinations(arr, 5);
        std::vector<std::vector<int> > expectedLarge;

        std::cout << "Test 3b | Input: ";
        printVector(arr);
        std::cout << ", k = 5 | Output: ";
        printCombinations(outLarge);
        std::cout << " | Expected: ";
        printCombinations(expectedLarge);
        std::cout << "\n";
        assert(outLarge == expectedLarge);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
#include <iostream>
#include <vector>

// Ham de quy quay lui sinh tat ca to hop khong giam cac so tu 1..n co tong bang remaining
void backtrackCombinations(int start, int remaining,
                           std::vector<int>& current,
                           std::vector<std::vector<int> >& result) {
    if (remaining == 0) {
        result.push_back(current);
        return;
    }

    // Chi chon so >= start de tranh sinh cac hoan vi trung lap
    for (int num = start; num <= remaining; ++num) {
        current.push_back(num);
        backtrackCombinations(num, remaining - num, current, result);
        current.pop_back();
    }
}

// Tra ve tat ca cac cach phan tich so nguyen duong n thanh tong cac so tu 1 den n
std::vector<std::vector<int> > findCombinationsWithSumN(int n) {
    std::vector<std::vector<int> > result;
    if (n <= 0) {
        return result;
    }

    std::vector<int> current;
    backtrackCombinations(1, n, current, result);
    return result;
}

void printCombinations(const std::vector<std::vector<int> >& combos) {
    std::cout << "[";
    for (size_t i = 0; i < combos.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "{";
        for (size_t j = 0; j < combos[i].size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << combos[i][j];
        }
        std::cout << "}";
    }
    std::cout << "]";
}

int main() {
    // Test 1: n = 4 (truong hop co ban)
    {
        int n = 4;
        std::vector<std::vector<int> > expected = {
            {1, 1, 1, 1},
            {1, 1, 2},
            {1, 3},
            {2, 2},
            {4}
        };
        std::vector<std::vector<int> > output = findCombinationsWithSumN(n);

        std::cout << "Test 1:\n";
        std::cout << "  Input: n = " << n << "\n";
        std::cout << "  Output: "; printCombinations(output); std::cout << "\n";
        std::cout << "  Expected: "; printCombinations(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Truong hop bien n = 0 va n = 1
    {
        int n0 = 0;
        std::vector<std::vector<int> > expected0;
        std::vector<std::vector<int> > output0 = findCombinationsWithSumN(n0);

        int n1 = 1;
        std::vector<std::vector<int> > expected1 = {{1}};
        std::vector<std::vector<int> > output1 = findCombinationsWithSumN(n1);

        std::cout << "Test 2:\n";
        std::cout << "  Input: n = 0 and n = 1\n";
        std::cout << "  Output (n=0): "; printCombinations(output0);
        std::cout << "; Output (n=1): "; printCombinations(output1); std::cout << "\n";
        std::cout << "  Expected (n=0): "; printCombinations(expected0);
        std::cout << "; Expected (n=1): "; printCombinations(expected1); std::cout << "\n";
        assert(output0 == expected0);
        assert(output1 == expected1);
    }

    // Test 3: n = 5 (kiem tra day du 7 phan hoach va tong moi phan hoach)
    {
        int n = 5;
        std::vector<std::vector<int> > expected = {
            {1, 1, 1, 1, 1},
            {1, 1, 1, 2},
            {1, 1, 3},
            {1, 2, 2},
            {1, 4},
            {2, 3},
            {5}
        };
        std::vector<std::vector<int> > output = findCombinationsWithSumN(n);

        std::cout << "Test 3:\n";
        std::cout << "  Input: n = " << n << "\n";
        std::cout << "  Output: "; printCombinations(output); std::cout << "\n";
        std::cout << "  Expected: "; printCombinations(expected); std::cout << "\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

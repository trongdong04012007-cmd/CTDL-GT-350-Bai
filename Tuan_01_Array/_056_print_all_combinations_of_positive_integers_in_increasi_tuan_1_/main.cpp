#include <iostream>
#include <vector>
#include <cassert>

// Quay lui sinh tat ca cac to hop so nguyen duong theo thu tu khong giam co tong bang remaining
static void backtrack(int remaining, int startVal,
                      std::vector<int>& current,
                      std::vector<std::vector<int> >& results) {
    if (remaining == 0) {
        results.push_back(current);
        return;
    }

    // Chi chon so >= startVal de dam bao day khong giam va khong trung lap to hop
    for (int num = startVal; num <= remaining; ++num) {
        current.push_back(num);
        backtrack(remaining - num, num, current, results);
        current.pop_back();
    }
}

// Tra ve tat ca cac to hop so nguyen duong theo thu tu khong giam co tong bang n
std::vector<std::vector<int> > findSumCombinations(int n) {
    std::vector<std::vector<int> > results;
    if (n <= 0) {
        return results;
    }
    std::vector<int> current;
    backtrack(n, 1, current, results);
    return results;
}

static void printCombinations(const std::vector<std::vector<int> >& combos) {
    std::cout << "[";
    for (size_t i = 0; i < combos.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "{";
        for (size_t j = 0; j < combos[i].size(); ++j) {
            if (j > 0) {
                std::cout << ",";
            }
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
        std::vector<std::vector<int> > output = findSumCombinations(n);

        std::cout << "Test 1 | Input: n=" << n << " | Output: ";
        printCombinations(output);
        std::cout << " | Expected: ";
        printCombinations(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 2: Truong hop bien n = 0 va n = 1
    {
        std::vector<std::vector<int> > out0 = findSumCombinations(0);
        std::cout << "Test 2a | Input: n=0 | Output: ";
        printCombinations(out0);
        std::cout << " | Expected: []\n";
        assert(out0.empty());

        std::vector<std::vector<int> > expected1 = {{1}};
        std::vector<std::vector<int> > out1 = findSumCombinations(1);
        std::cout << "Test 2b | Input: n=1 | Output: ";
        printCombinations(out1);
        std::cout << " | Expected: [{1}]\n";
        assert(out1 == expected1);
    }

    // Test 3: n = 5 (kiem tra thu tu tu dien va day du phan hoach)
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
        std::vector<std::vector<int> > output = findSumCombinations(n);

        std::cout << "Test 3 | Input: n=" << n << " | Output: ";
        printCombinations(output);
        std::cout << " | Expected: ";
        printCombinations(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 4: n am (khong co to hop so nguyen duong)
    {
        int n = -3;
        std::vector<std::vector<int> > output = findSumCombinations(n);

        std::cout << "Test 4 | Input: n=" << n << " | Output: ";
        printCombinations(output);
        std::cout << " | Expected: []\n";

        assert(output.empty());
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

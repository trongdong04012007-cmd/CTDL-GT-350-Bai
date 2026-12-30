#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Tinh khoang cach (gap) tiep theo theo cong thuc ceil(gap / 2.0)
static int nextGap(int gap) {
    if (gap <= 1) {
        return 0;
    }
    return (gap / 2) + (gap % 2);
}

// Truy cap phan tu tai chi so ao idx trong mang gop [X | Y]
static int& getElement(std::vector<int>& x, std::vector<int>& y, int m, int idx) {
    if (idx < m) {
        return x[idx];
    }
    return y[idx - m];
}

// Tron tai cho hai mang da sap xep X (co m) va Y (co n) bang phuong phap Gap
void inplaceMerge(std::vector<int>& x, std::vector<int>& y) {
    int m = static_cast<int>(x.size());
    int n = static_cast<int>(y.size());
    if (m == 0 || n == 0) {
        return;
    }

    int total = m + n;
    for (int gap = nextGap(total); gap > 0; gap = nextGap(gap)) {
        for (int i = 0; i + gap < total; ++i) {
            int& leftVal = getElement(x, y, m, i);
            int& rightVal = getElement(x, y, m, i + gap);
            if (leftVal > rightVal) {
                std::swap(leftVal, rightVal);
            }
        }
    }
}

static std::string vecToString(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

static void runTest(int testId,
                    std::vector<int> x,
                    std::vector<int> y,
                    const std::vector<int>& expectedX,
                    const std::vector<int>& expectedY) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : X = " << vecToString(x) << ", Y = " << vecToString(y) << "\n";

    inplaceMerge(x, y);

    std::cout << "  Output  : X = " << vecToString(x) << ", Y = " << vecToString(y) << "\n";
    std::cout << "  Expected: X = " << vecToString(expectedX) << ", Y = " << vecToString(expectedY) << "\n\n";

    assert(x == expectedX);
    assert(y == expectedY);
}

int main() {
    // Test 1: Truong hop co ban co phan tu xen ke
    runTest(1,
            {1, 4, 7, 8, 10},
            {2, 3, 9},
            {1, 2, 3, 4, 7},
            {8, 9, 10});

    // Test 2: Mang co so am va gia tri trung lap
    runTest(2,
            {-5, -1, 3, 3, 8},
            {-10, -1, 2, 10},
            {-10, -5, -1, -1, 2},
            {3, 3, 8, 10});

    // Test 3: Truong hop bien (mot mang rong)
    runTest(3,
            {},
            {1, 2, 3},
            {},
            {1, 2, 3});

    // Test 4: Hai mang 1 phan tu bi dao thu tu
    runTest(4,
            {9},
            {4},
            {4},
            {9});

    std::cout << "All tests passed!\n";
    return 0;
}

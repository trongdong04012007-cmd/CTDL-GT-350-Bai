#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Tron mang Y (kich thuoc n) vao cac vi tri trong (gia tri 0) cua mang X (kich thuoc m)
void mergeWithConstraints(std::vector<int>& x, const std::vector<int>& y) {
    int m = static_cast<int>(x.size());
    int n = static_cast<int>(y.size());
    if (n == 0) {
        return;
    }

    // Buoc 1: Don cac phan tu khac 0 cua X ve dau mang, giu nguyen thu tu tang dan
    int k = 0;
    for (int i = 0; i < m; ++i) {
        if (x[i] != 0) {
            x[k++] = x[i];
        }
    }

    // Buoc 2: Tron X[0..k-1] va Y[0..n-1] tu cuoi ve dau mang X
    int i = k - 1;
    int j = n - 1;
    int write = k + n - 1;

    while (i >= 0 && j >= 0) {
        if (x[i] > y[j]) {
            x[write--] = x[i--];
        } else {
            x[write--] = y[j--];
        }
    }

    // Copy cac phan tu con lai cua Y (neu co); phan con lai cua X da nam dung cho
    while (j >= 0) {
        x[write--] = y[j--];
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
                    const std::vector<int>& y,
                    const std::vector<int>& expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : X = " << vecToString(x) << ", Y = " << vecToString(y) << "\n";

    mergeWithConstraints(x, y);

    std::cout << "  Output  : " << vecToString(x) << "\n";
    std::cout << "  Expected: " << vecToString(expected) << "\n\n";

    assert(x == expected);
}

int main() {
    // Test 1: Truong hop co ban
    runTest(1,
            {0, 2, 0, 3, 0, 5, 6, 0, 0},
            {1, 8, 9, 10, 15},
            {1, 2, 3, 5, 6, 8, 9, 10, 15});

    // Test 2: Mang co so am va gia tri trung lap
    runTest(2,
            {-5, 0, -1, 0, 4, 0},
            {-10, -1, 7},
            {-10, -5, -1, -1, 4, 7});

    // Test 3: Toan bo mang X la o trong (chua 0)
    runTest(3,
            {0, 0, 0},
            {2, 4, 6},
            {2, 4, 6});

    // Test 4: Mang Y rong
    runTest(4,
            {1, 3, 5},
            {},
            {1, 3, 5});

    std::cout << "All tests passed!\n";
    return 0;
}

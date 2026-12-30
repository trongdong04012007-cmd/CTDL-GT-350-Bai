#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

// Tim gia tri lon nhat cua M[c][d] - M[a][b] voi c > a va d > b
// Su dung quy hoach dong cuon hang (O(R * C) thoi gian, O(C) khong gian phu)
int findMaxDiff(const std::vector<std::vector<int>>& mat) {
    if (mat.size() < 2 || mat[0].size() < 2) {
        return INT_MIN;
    }

    int rows = (int)mat.size();
    int cols = (int)mat[0].size();
    int maxVal = INT_MIN;

    // nextRowMax[j] luu gia tri lon nhat trong vung con [i+1..rows-1][j..cols-1]
    std::vector<int> nextRowMax(cols, INT_MIN);
    std::vector<int> currRowMax(cols, INT_MIN);

    // Khoi tao hang cuoi cung (tu phai sang trai)
    nextRowMax[cols - 1] = mat[rows - 1][cols - 1];
    for (int j = cols - 2; j >= 0; --j) {
        nextRowMax[j] = std::max(mat[rows - 1][j], nextRowMax[j + 1]);
    }

    // Duyet nguoc tu hang rows - 2 len hang 0
    for (int i = rows - 2; i >= 0; --i) {
        // O cuoi cung cua hang i khong the lam (a, b) vi khong co d > j
        currRowMax[cols - 1] = std::max(mat[i][cols - 1], nextRowMax[cols - 1]);

        for (int j = cols - 2; j >= 0; --j) {
            // Tai vi tri (a = i, b = j), gia tri M[c][d] lon nhat thoa c > i, d > j
            // chinh la nextRowMax[j + 1]
            int candidate = nextRowMax[j + 1] - mat[i][j];
            if (candidate > maxVal) {
                maxVal = candidate;
            }

            // Cap nhat currRowMax[j] = max(mat[i][j], currRowMax[j + 1], nextRowMax[j])
            currRowMax[j] = std::max(mat[i][j], std::max(currRowMax[j + 1], nextRowMax[j]));
        }

        // Chuyen mang cuon cho lan lap hang phia tren
        nextRowMax.swap(currRowMax);
    }

    return maxVal;
}

void printMatrix(const std::vector<std::vector<int>>& mat) {
    std::cout << "[";
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "[";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? ", " : "");
        }
        std::cout << "]" << (i + 1 < mat.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran 5x5 kinh dien
    {
        std::vector<std::vector<int>> mat = {
            {1, 2, -1, -4, -20},
            {-8, -3, 4, 2, 1},
            {3, 8, 6, 1, 3},
            {-4, -1, 1, 7, -6},
            {0, -4, 10, -5, 1}
        };
        int expected = 18; // M[4][2] - M[1][0] = 10 - (-8) = 18
        int output = findMaxDiff(mat);

        std::cout << "Test 1\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
    }

    // Test 2: Ma tran giam nghiem ngat (ket qua am)
    {
        std::vector<std::vector<int>> mat = {
            {9, 8, 7},
            {6, 5, 4},
            {3, 2, 1}
        };
        int expected = -4;
        int output = findMaxDiff(mat);

        std::cout << "Test 2\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
    }

    // Test 3: Ma tran nho nhat hop le (2x2)
    {
        std::vector<std::vector<int>> mat = {
            {1, 2},
            {3, 10}
        };
        int expected = 9; // 10 - 1
        int output = findMaxDiff(mat);

        std::cout << "Test 3\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
    }

    // Test 4: Truong hop bien - kich thuoc nho hon 2x2
    {
        std::vector<std::vector<int>> mat = {
            {42}
        };
        int expected = INT_MIN;
        int output = findMaxDiff(mat);

        std::cout << "Test 4\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: " << output << "\nExpected: " << expected << "\n\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

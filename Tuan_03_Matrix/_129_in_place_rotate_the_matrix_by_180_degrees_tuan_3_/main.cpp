#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Xoay ma tran tai cho (in-place) mot goc 180 do - O(M * N) thoi gian, O(1) khong gian
void rotateMatrix180(std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    // Hoan doi phan tu (r, c) voi phan tu doi xung qua tam (rows - 1 - r, cols - 1 - c)
    for (int r = 0; r < rows / 2; ++r) {
        for (int c = 0; c < cols; ++c) {
            std::swap(mat[r][c], mat[rows - 1 - r][cols - 1 - c]);
        }
    }

    // Neu so hang la le, dao nguoc hang chinh giua
    if (rows % 2 == 1) {
        int mid = rows / 2;
        for (int c = 0; c < cols / 2; ++c) {
            std::swap(mat[mid][c], mat[mid][cols - 1 - c]);
        }
    }
}

void printMatrix(const std::vector<std::vector<int> >& mat) {
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j];
            if (j + 1 < mat[i].size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]\n";
    }
}

int main() {
    // Test 1: Co ban - ma tran vuong kich thuoc chan 4x4
    std::vector<std::vector<int> > mat1 = {
        { 1,  2,  3,  4},
        { 5,  6,  7,  8},
        { 9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    std::vector<std::vector<int> > expected1 = {
        {16, 15, 14, 13},
        {12, 11, 10,  9},
        { 8,  7,  6,  5},
        { 4,  3,  2,  1}
    };
    rotateMatrix180(mat1);
    std::cout << "Test 1 (4x4):\nOutput:\n";
    printMatrix(mat1);
    std::cout << "Expected:\n";
    printMatrix(expected1);
    std::cout << "\n";
    assert(mat1 == expected1);

    // Test 2: Truong hop bien - ma tran rong va ma tran 1x1
    std::vector<std::vector<int> > mat2_empty;
    rotateMatrix180(mat2_empty);
    assert(mat2_empty.empty());

    std::vector<std::vector<int> > mat2_single = {{42}};
    std::vector<std::vector<int> > expected2_single = {{42}};
    rotateMatrix180(mat2_single);
    std::cout << "Test 2 (1x1): Output = [[" << mat2_single[0][0]
              << "]], Expected = [[42]]\n\n";
    assert(mat2_single == expected2_single);

    // Test 3: Truong hop dac biet - ma tran hinh chu nhat so hang le 3x4
    std::vector<std::vector<int> > mat3 = {
        {1,  2,  3,  4},
        {5,  6,  7,  8},
        {9, 10, 11, 12}
    };
    std::vector<std::vector<int> > expected3 = {
        {12, 11, 10, 9},
        { 8,  7,  6, 5},
        { 4,  3,  2, 1}
    };
    rotateMatrix180(mat3);
    std::cout << "Test 3 (Rectangular 3x4):\nOutput:\n";
    printMatrix(mat3);
    std::cout << "Expected:\n";
    printMatrix(expected3);
    std::cout << "\n";
    assert(mat3 == expected3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

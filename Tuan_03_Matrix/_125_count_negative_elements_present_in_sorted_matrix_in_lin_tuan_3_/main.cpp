#include <cassert>
#include <iostream>
#include <vector>

// Dem so phan tu am trong ma tran da sap xep tang dan theo hang va cot - O(M + N)
int countNegatives(const std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return 0;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    // Bat dau tu goc tren ben phai (hang 0, cot cuoi)
    int r = 0;
    int c = cols - 1;
    int count = 0;

    while (r < rows && c >= 0) {
        if (mat[r][c] < 0) {
            // Vi hang r tang dan, tat ca phan tu tu cot 0 den cot c deu am
            count += (c + 1);
            ++r;
        } else {
            // Phan tu >= 0, loai bo cot c va dich sang trai
            --c;
        }
    }

    return count;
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
    // Test 1: Truong hop co ban - ma tran vuong co so am, so 0 va so duong
    std::vector<std::vector<int> > mat1 = {
        {-7, -3, -1, 5},
        {-5, -2,  0, 6},
        {-3,  0,  3, 7},
        { 1,  2,  4, 8}
    };
    int expected1 = 6;
    int out1 = countNegatives(mat1);
    std::cout << "Test 1:\nInput:\n";
    printMatrix(mat1);
    std::cout << "Output: " << out1 << ", Expected: " << expected1 << "\n\n";
    assert(out1 == expected1);

    // Test 2: Truong hop bien - ma tran rong va ma tran 1x1
    std::vector<std::vector<int> > mat2_empty;
    int expected2a = 0;
    int out2a = countNegatives(mat2_empty);
    std::cout << "Test 2a (Empty matrix):\nOutput: " << out2a
              << ", Expected: " << expected2a << "\n";
    assert(out2a == expected2a);

    std::vector<std::vector<int> > mat2_single = {{-10}};
    int expected2b = 1;
    int out2b = countNegatives(mat2_single);
    std::cout << "Test 2b (1x1 negative):\nInput:\n";
    printMatrix(mat2_single);
    std::cout << "Output: " << out2b << ", Expected: " << expected2b << "\n\n";
    assert(out2b == expected2b);

    // Test 3: Truong hop dac biet - ma tran hinh chu nhat toan so am hoac toan so khong am
    std::vector<std::vector<int> > mat3_all_neg = {
        {-9, -8, -7},
        {-6, -5, -4}
    };
    int expected3a = 6;
    int out3a = countNegatives(mat3_all_neg);
    std::cout << "Test 3a (All negative 2x3):\nInput:\n";
    printMatrix(mat3_all_neg);
    std::cout << "Output: " << out3a << ", Expected: " << expected3a << "\n";
    assert(out3a == expected3a);

    std::vector<std::vector<int> > mat3_non_neg = {
        {0, 1, 2},
        {3, 4, 5}
    };
    int expected3b = 0;
    int out3b = countNegatives(mat3_non_neg);
    std::cout << "Test 3b (All non-negative 2x3):\nInput:\n";
    printMatrix(mat3_non_neg);
    std::cout << "Output: " << out3b << ", Expected: " << expected3b << "\n\n";
    assert(out3b == expected3b);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

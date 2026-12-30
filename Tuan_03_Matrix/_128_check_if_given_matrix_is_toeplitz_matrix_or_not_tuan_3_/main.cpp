#include <cassert>
#include <iostream>
#include <vector>

// Kiem tra ma tran co phai ma tran Toeplitz hay khong - O(M * N)
// Moi duong cheo tu tren-trai xuong duoi-phai deu co gia tri bang nhau
bool isToeplitzMatrix(const std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return true;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    for (int r = 1; r < rows; ++r) {
        for (int c = 1; c < cols; ++c) {
            if (mat[r][c] != mat[r - 1][c - 1]) {
                return false;
            }
        }
    }

    return true;
}

int main() {
    // Test 1: Co ban - ma tran chu nhat 4x5 la Toeplitz hop le
    std::vector<std::vector<int> > mat1 = {
        {3, 7, 0, 9, 8},
        {5, 3, 7, 0, 9},
        {6, 5, 3, 7, 0},
        {4, 6, 5, 3, 7}
    };
    bool out1 = isToeplitzMatrix(mat1);
    std::cout << "Test 1 (Valid 4x5 Toeplitz): Output = "
              << (out1 ? "true" : "false") << ", Expected = true\n";
    assert(out1 == true);

    // Test 2: Truong hop bien - ma tran rong va ma tran 1 hang / 1 cot
    std::vector<std::vector<int> > mat2_empty;
    std::vector<std::vector<int> > mat2_row = {{1, 2, 3, 4}};
    std::vector<std::vector<int> > mat2_col = {{1}, {2}, {3}};
    bool out2a = isToeplitzMatrix(mat2_empty);
    bool out2b = isToeplitzMatrix(mat2_row);
    bool out2c = isToeplitzMatrix(mat2_col);
    std::cout << "Test 2 (Empty / 1-row / 1-col): Outputs = "
              << out2a << ", " << out2b << ", " << out2c
              << ", Expected = 1, 1, 1\n";
    assert(out2a == true);
    assert(out2b == true);
    assert(out2c == true);

    // Test 3: Truong hop dac biet - khong phai ma tran Toeplitz (sai o phan tu cuoi)
    std::vector<std::vector<int> > mat3 = {
        {3, 7, 0, 9, 8},
        {5, 3, 7, 0, 9},
        {6, 5, 3, 7, 0},
        {4, 6, 5, 3, 8} // mat[3][4] = 8 != mat[2][3] = 7
    };
    bool out3 = isToeplitzMatrix(mat3);
    std::cout << "Test 3 (Non-Toeplitz 4x5): Output = "
              << (out3 ? "true" : "false") << ", Expected = false\n\n";
    assert(out3 == false);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

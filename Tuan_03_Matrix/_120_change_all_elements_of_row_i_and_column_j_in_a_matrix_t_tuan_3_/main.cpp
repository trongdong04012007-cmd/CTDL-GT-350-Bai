#include <cassert>
#include <iostream>
#include <vector>

// Dat toan bo hang i va cot j ve 0 neu o (i, j) ban dau bang 0 (in-place O(1) space)
void setZeroes(std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    bool firstRowHasZero = false;
    bool firstColHasZero = false;

    // Kiem tra hang dau tien co chua so 0 hay khong
    for (int j = 0; j < cols; ++j) {
        if (mat[0][j] == 0) {
            firstRowHasZero = true;
            break;
        }
    }

    // Kiem tra cot dau tien co chua so 0 hay khong
    for (int i = 0; i < rows; ++i) {
        if (mat[i][0] == 0) {
            firstColHasZero = true;
            break;
        }
    }

    // Dung hang 0 va cot 0 lam mang danh dau cho cac o ben trong
    for (int i = 1; i < rows; ++i) {
        for (int j = 1; j < cols; ++j) {
            if (mat[i][j] == 0) {
                mat[i][0] = 0;
                mat[0][j] = 0;
            }
        }
    }

    // Cap nhat cac o tu (1, 1) dua tren danh dau o hang 0 va cot 0
    for (int i = 1; i < rows; ++i) {
        for (int j = 1; j < cols; ++j) {
            if (mat[i][0] == 0 || mat[0][j] == 0) {
                mat[i][j] = 0;
            }
        }
    }

    // Xu ly rieng hang dau tien neu ban dau no co so 0
    if (firstRowHasZero) {
        for (int j = 0; j < cols; ++j) {
            mat[0][j] = 0;
        }
    }

    // Xu ly rieng cot dau tien neu ban dau no co so 0
    if (firstColHasZero) {
        for (int i = 0; i < rows; ++i) {
            mat[i][0] = 0;
        }
    }
}

void printMatrix(const std::vector<std::vector<int> >& mat) {
    if (mat.empty()) {
        std::cout << "  []\n";
        return;
    }
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? ", " : "");
        }
        std::cout << "]\n";
    }
}

void runTest(int id,
             const std::vector<std::vector<int> >& input,
             const std::vector<std::vector<int> >& expected) {
    std::vector<std::vector<int> > mat = input;
    setZeroes(mat);

    std::cout << "Test " << id << ":\n";
    std::cout << "Input:\n";
    printMatrix(input);
    std::cout << "Output:\n";
    printMatrix(mat);
    std::cout << "Expected:\n";
    printMatrix(expected);
    std::cout << "\n";

    assert(mat == expected);
}

int main() {
    // Test 1: Ma tran co nhieu so 0 ca o bien lan ben trong
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 1, 0, 1, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 0, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 1});
    in1.push_back(std::vector<int>{0, 1, 1, 1, 1});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{0, 0, 0, 0, 0});
    exp1.push_back(std::vector<int>{0, 1, 0, 0, 1});
    exp1.push_back(std::vector<int>{0, 0, 0, 0, 0});
    exp1.push_back(std::vector<int>{0, 1, 0, 0, 1});
    exp1.push_back(std::vector<int>{0, 0, 0, 0, 0});
    runTest(1, in1, exp1);

    // Test 2: Truong hop bien ma tran 1x1 va ma tran khong co so 0
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{0});
    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{0});
    runTest(2, in2, exp2);

    // Test 3: Ma tran co so am va khong co so 0 nao
    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{-5, 2, 3});
    in3.push_back(std::vector<int>{4, -1, 6});
    std::vector<std::vector<int> > exp3 = in3;
    runTest(3, in3, exp3);

    // Test 4: Ma tran chua so 0 o chinh giua va gia tri am
    std::vector<std::vector<int> > in4;
    in4.push_back(std::vector<int>{-1, 2, 3, 4});
    in4.push_back(std::vector<int>{5, 0, 7, 8});
    in4.push_back(std::vector<int>{9, 10, -2, 12});

    std::vector<std::vector<int> > exp4;
    exp4.push_back(std::vector<int>{-1, 0, 3, 4});
    exp4.push_back(std::vector<int>{0, 0, 0, 0});
    exp4.push_back(std::vector<int>{9, 0, -2, 12});
    runTest(4, in4, exp4);

    std::cout << "All tests passed!\n";
    return 0;
}

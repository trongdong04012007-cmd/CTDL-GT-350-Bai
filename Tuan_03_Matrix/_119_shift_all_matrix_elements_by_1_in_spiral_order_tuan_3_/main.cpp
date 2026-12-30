#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Dich tat ca cac phan tu cua ma tran theo thu tu xoan oc len 1 vi tri (in-place)
void shiftMatrixSpiral(std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;

    // Luu gia tri dau tien; cuoi vong lap prev se giu phan tu cuoi cua xoan oc
    int prev = mat[0][0];

    while (top <= bottom && left <= right) {
        // 1. Duyet canh tren tu trai sang phai
        for (int j = left; j <= right; ++j) {
            std::swap(prev, mat[top][j]);
        }
        ++top;

        // 2. Duyet canh phai tu tren xuong duoi
        for (int i = top; i <= bottom; ++i) {
            std::swap(prev, mat[i][right]);
        }
        --right;

        // 3. Duyet canh duoi tu phai sang trai (neu van con hang)
        if (top <= bottom) {
            for (int j = right; j >= left; --j) {
                std::swap(prev, mat[bottom][j]);
            }
            --bottom;
        }

        // 4. Duyet canh trai tu duoi len tren (neu van con cot)
        if (left <= right) {
            for (int i = bottom; i >= top; --i) {
                std::swap(prev, mat[i][left]);
            }
            ++left;
        }
    }

    // Phan tu cuoi cung trong xoan oc duoc dua ve o dau tien (0, 0)
    mat[0][0] = prev;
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
    shiftMatrixSpiral(mat);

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
    // Test 1: Ma tran hinh chu nhat 3x4 co ban
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 2, 3, 4});
    in1.push_back(std::vector<int>{10, 11, 12, 5});
    in1.push_back(std::vector<int>{9, 8, 7, 6});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{12, 1, 2, 3});
    exp1.push_back(std::vector<int>{9, 10, 11, 4});
    exp1.push_back(std::vector<int>{8, 7, 6, 5});
    runTest(1, in1, exp1);

    // Test 2: Truong hop bien 1x1 va 1x4
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{42});
    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{42});
    runTest(2, in2, exp2);

    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{1, 2, 3, 4});
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{4, 1, 2, 3});
    runTest(3, in3, exp3);

    // Test 4: Ma tran vuong 4x4 co so am va so trung lap
    std::vector<std::vector<int> > in4;
    in4.push_back(std::vector<int>{-1, 0, 1, 2});
    in4.push_back(std::vector<int>{3, 4, 5, 6});
    in4.push_back(std::vector<int>{7, 8, 9, 10});
    in4.push_back(std::vector<int>{11, 12, 13, 14});

    // Xoan oc: -1, 0, 1, 2, 6, 10, 14, 13, 12, 11, 7, 3, 4, 5, 9, 8
    // Sau khi dich 1: 8, -1, 0, 1, 2, 6, 10, 14, 13, 12, 11, 7, 3, 4, 5, 9
    std::vector<std::vector<int> > exp4;
    exp4.push_back(std::vector<int>{8, -1, 0, 1});
    exp4.push_back(std::vector<int>{7, 3, 4, 2});
    exp4.push_back(std::vector<int>{11, 9, 5, 6});
    exp4.push_back(std::vector<int>{12, 13, 14, 10});
    runTest(4, in4, exp4);

    std::cout << "All tests passed!\n";
    return 0;
}

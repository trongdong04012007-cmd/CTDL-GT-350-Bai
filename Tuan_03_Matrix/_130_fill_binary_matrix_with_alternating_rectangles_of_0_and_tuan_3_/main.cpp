#include <cassert>
#include <iostream>
#include <vector>

// Tao ma tran nhi phan M x N gom cac hinh chu nhat dong tam xen ke 1 va 0
// Vong ngoai cung dien gia tri 1, vong ke tiep dien 0, xen ke vao trong
std::vector<std::vector<int> > fillAlternatingRectangles(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        return std::vector<std::vector<int> >();
    }

    std::vector<std::vector<int> > mat(rows, std::vector<int>(cols, 0));

    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    int val = 1;

    while (top <= bottom && left <= right) {
        // Dien canh tren
        for (int c = left; c <= right; ++c) {
            mat[top][c] = val;
        }
        ++top;

        // Dien canh phai
        for (int r = top; r <= bottom; ++r) {
            mat[r][right] = val;
        }
        --right;

        // Dien canh duoi (neu van con hang)
        if (top <= bottom) {
            for (int c = right; c >= left; --c) {
                mat[bottom][c] = val;
            }
            --bottom;
        }

        // Dien canh trai (neu van con cot)
        if (left <= right) {
            for (int r = bottom; r >= top; --r) {
                mat[r][left] = val;
            }
            ++left;
        }

        // Dao gia tri giua 1 va 0 cho lop ben trong
        val = 1 - val;
    }

    return mat;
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
    // Test 1: Co ban - ma tran 5x6 co 3 lop xen ke 1 -> 0 -> 1
    std::vector<std::vector<int> > out1 = fillAlternatingRectangles(5, 6);
    std::vector<std::vector<int> > expected1 = {
        {1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1}
    };
    std::cout << "Test 1 (5x6):\nOutput:\n";
    printMatrix(out1);
    std::cout << "Expected:\n";
    printMatrix(expected1);
    std::cout << "\n";
    assert(out1 == expected1);

    // Test 2: Truong hop bien - kich thuoc 0x0, 1x1, 1x5
    assert(fillAlternatingRectangles(0, 5).empty());
    assert(fillAlternatingRectangles(5, 0).empty());

    std::vector<std::vector<int> > out2a = fillAlternatingRectangles(1, 1);
    std::vector<std::vector<int> > expected2a = {{1}};
    assert(out2a == expected2a);

    std::vector<std::vector<int> > out2b = fillAlternatingRectangles(1, 5);
    std::vector<std::vector<int> > expected2b = {{1, 1, 1, 1, 1}};
    std::cout << "Test 2 (1x1 and 1x5):\nOutput 1x5:\n";
    printMatrix(out2b);
    std::cout << "\n";
    assert(out2b == expected2b);

    // Test 3: Truong hop dac biet - ma tran 4x4 kich thuoc chan
    std::vector<std::vector<int> > out3 = fillAlternatingRectangles(4, 4);
    std::vector<std::vector<int> > expected3 = {
        {1, 1, 1, 1},
        {1, 0, 0, 1},
        {1, 0, 0, 1},
        {1, 1, 1, 1}
    };
    std::cout << "Test 3 (4x4):\nOutput:\n";
    printMatrix(out3);
    std::cout << "Expected:\n";
    printMatrix(expected3);
    std::cout << "\n";
    assert(out3 == expected3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

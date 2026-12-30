#include <cassert>
#include <iostream>
#include <vector>

// Ham tao ma tran kich thuoc rows x cols dien theo thu tu xoan oc tu mang 1 chieu
std::vector<std::vector<int> > createSpiralMatrix(const std::vector<int>& arr, int rows, int cols) {
    if (rows <= 0 || cols <= 0 || (int)arr.size() != rows * cols) {
        return std::vector<std::vector<int> >();
    }

    std::vector<std::vector<int> > matrix(rows, std::vector<int>(cols, 0));
    int top = 0;
    int bottom = rows - 1;
    int left = 0;
    int right = cols - 1;
    int idx = 0;

    while (top <= bottom && left <= right) {
        // 1. Dien hang tren cung tu trai sang phai
        for (int col = left; col <= right; ++col) {
            matrix[top][col] = arr[idx++];
        }
        ++top;

        // 2. Dien cot ben phai tu tren xuong duoi
        for (int row = top; row <= bottom; ++row) {
            matrix[row][right] = arr[idx++];
        }
        --right;

        // 3. Dien hang duoi cung tu phai sang trai (neu van con hang)
        if (top <= bottom) {
            for (int col = right; col >= left; --col) {
                matrix[bottom][col] = arr[idx++];
            }
            --bottom;
        }

        // 4. Dien cot ben trai tu duoi len tren (neu van con cot)
        if (left <= right) {
            for (int row = bottom; row >= top; --row) {
                matrix[row][left] = arr[idx++];
            }
            ++left;
        }
    }

    return matrix;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (int i = 0; i < (int)v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < (int)v.size()) std::cout << ", ";
    }
    std::cout << "]";
}

void printMatrix(const std::vector<std::vector<int> >& mat) {
    std::cout << "[";
    for (int i = 0; i < (int)mat.size(); ++i) {
        std::cout << "[";
        for (int j = 0; j < (int)mat[i].size(); ++j) {
            std::cout << mat[i][j];
            if (j + 1 < (int)mat[i].size()) std::cout << ", ";
        }
        std::cout << "]";
        if (i + 1 < (int)mat.size()) std::cout << ", ";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Tao ma tran hinh chu nhat 3x4 tu mang 12 phan tu
    {
        std::vector<int> arr{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};
        std::vector<std::vector<int> > expected;
        expected.push_back(std::vector<int>{1, 2, 3, 4});
        expected.push_back(std::vector<int>{10, 11, 12, 5});
        expected.push_back(std::vector<int>{9, 8, 7, 6});

        std::vector<std::vector<int> > output = createSpiralMatrix(arr, 3, 4);
        std::cout << "Test 1 (3x4):\nInput: arr = ";
        printVector(arr);
        std::cout << ", rows = 3, cols = 4\nOutput: ";
        printMatrix(output);
        std::cout << "\nExpected: ";
        printMatrix(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Tao ma tran vuong 3x3 voi so am va trung lap
    {
        std::vector<int> arr{-5, 0, 2, 2, 7, -1, 3, 4, 9};
        std::vector<std::vector<int> > expected;
        expected.push_back(std::vector<int>{-5, 0, 2});
        expected.push_back(std::vector<int>{4, 9, 2});
        expected.push_back(std::vector<int>{3, -1, 7});

        std::vector<std::vector<int> > output = createSpiralMatrix(arr, 3, 3);
        std::cout << "Test 2 (3x3 negative & duplicate):\nInput: arr = ";
        printVector(arr);
        std::cout << ", rows = 3, cols = 3\nOutput: ";
        printMatrix(output);
        std::cout << "\nExpected: ";
        printMatrix(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien - ma tran 1x1 va ma tran 0x0 (rong)
    {
        std::vector<int> arr1{-42};
        std::vector<std::vector<int> > exp1;
        exp1.push_back(std::vector<int>{-42});
        std::vector<std::vector<int> > out1 = createSpiralMatrix(arr1, 1, 1);

        std::cout << "Test 3a (1x1):\nInput: arr = ";
        printVector(arr1);
        std::cout << ", rows = 1, cols = 1\nOutput: ";
        printMatrix(out1);
        std::cout << "\nExpected: ";
        printMatrix(exp1);
        std::cout << "\n\n";
        assert(out1 == exp1);

        std::vector<int> arrEmpty;
        std::vector<std::vector<int> > expEmpty;
        std::vector<std::vector<int> > outEmpty = createSpiralMatrix(arrEmpty, 0, 0);

        std::cout << "Test 3b (0x0 empty):\nInput: arr = ";
        printVector(arrEmpty);
        std::cout << ", rows = 0, cols = 0\nOutput: ";
        printMatrix(outEmpty);
        std::cout << "\nExpected: ";
        printMatrix(expEmpty);
        std::cout << "\n\n";
        assert(outEmpty == expEmpty);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

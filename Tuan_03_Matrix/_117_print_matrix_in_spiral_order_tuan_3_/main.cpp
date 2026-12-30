#include <cassert>
#include <iostream>
#include <vector>

// Ham duyet ma tran theo thu tu xoan oc chieu kim dong ho
std::vector<int> spiralOrder(const std::vector<std::vector<int> >& matrix) {
    std::vector<int> result;
    if (matrix.empty() || matrix[0].empty()) {
        return result;
    }

    int top = 0;
    int bottom = (int)matrix.size() - 1;
    int left = 0;
    int right = (int)matrix[0].size() - 1;

    while (top <= bottom && left <= right) {
        // 1. Duyet hang tren cung tu trai sang phai
        for (int col = left; col <= right; ++col) {
            result.push_back(matrix[top][col]);
        }
        ++top;

        // 2. Duyet cot ben phai tu tren xuong duoi
        for (int row = top; row <= bottom; ++row) {
            result.push_back(matrix[row][right]);
        }
        --right;

        // 3. Duyet hang duoi cung tu phai sang trai (neu van con hang)
        if (top <= bottom) {
            for (int col = right; col >= left; --col) {
                result.push_back(matrix[bottom][col]);
            }
            --bottom;
        }

        // 4. Duyet cot ben trai tu duoi len tren (neu van con cot)
        if (left <= right) {
            for (int row = bottom; row >= top; --row) {
                result.push_back(matrix[row][left]);
            }
            ++left;
        }
    }

    return result;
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

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (int i = 0; i < (int)v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < (int)v.size()) std::cout << ", ";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran hinh chu nhat 3x4 co ban
    {
        std::vector<std::vector<int> > input;
        input.push_back(std::vector<int>{1, 2, 3, 4});
        input.push_back(std::vector<int>{5, 6, 7, 8});
        input.push_back(std::vector<int>{9, 10, 11, 12});

        std::vector<int> expected{1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7};
        std::vector<int> output = spiralOrder(input);

        std::cout << "Test 1:\nInput: ";
        printMatrix(input);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Ma tran 1x1, 1 hang va 1 cot
    {
        std::vector<std::vector<int> > mat1x1;
        mat1x1.push_back(std::vector<int>{42});
        std::vector<int> exp1x1{42};
        std::vector<int> out1x1 = spiralOrder(mat1x1);

        std::cout << "Test 2a (1x1):\nInput: ";
        printMatrix(mat1x1);
        std::cout << "\nOutput: ";
        printVector(out1x1);
        std::cout << "\nExpected: ";
        printVector(exp1x1);
        std::cout << "\n\n";
        assert(out1x1 == exp1x1);

        std::vector<std::vector<int> > mat4x1;
        mat4x1.push_back(std::vector<int>{10});
        mat4x1.push_back(std::vector<int>{20});
        mat4x1.push_back(std::vector<int>{30});
        mat4x1.push_back(std::vector<int>{40});
        std::vector<int> exp4x1{10, 20, 30, 40};
        std::vector<int> out4x1 = spiralOrder(mat4x1);

        std::cout << "Test 2b (4x1):\nInput: ";
        printMatrix(mat4x1);
        std::cout << "\nOutput: ";
        printVector(out4x1);
        std::cout << "\nExpected: ";
        printVector(exp4x1);
        std::cout << "\n\n";
        assert(out4x1 == exp4x1);
    }

    // Test 3: Ma tran rong va ma tran vuong 3x3 co so am va gia tri trung lap
    {
        std::vector<std::vector<int> > matEmpty;
        std::vector<int> expEmpty;
        std::vector<int> outEmpty = spiralOrder(matEmpty);

        std::cout << "Test 3a (empty):\nInput: ";
        printMatrix(matEmpty);
        std::cout << "\nOutput: ";
        printVector(outEmpty);
        std::cout << "\nExpected: ";
        printVector(expEmpty);
        std::cout << "\n\n";
        assert(outEmpty == expEmpty);

        std::vector<std::vector<int> > mat3x3;
        mat3x3.push_back(std::vector<int>{-1, 0, -1});
        mat3x3.push_back(std::vector<int>{5, 9, -3});
        mat3x3.push_back(std::vector<int>{2, 2, 8});
        std::vector<int> exp3x3{-1, 0, -1, -3, 8, 2, 2, 5, 9};
        std::vector<int> out3x3 = spiralOrder(mat3x3);

        std::cout << "Test 3b (3x3 negative & duplicate):\nInput: ";
        printMatrix(mat3x3);
        std::cout << "\nOutput: ";
        printVector(out3x3);
        std::cout << "\nExpected: ";
        printVector(exp3x3);
        std::cout << "\n\n";
        assert(out3x3 == exp3x3);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

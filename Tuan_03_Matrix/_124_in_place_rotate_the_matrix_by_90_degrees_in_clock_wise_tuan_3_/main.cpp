#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Xoay ma tran vuong NxN 90 do theo chieu kim dong ho tai cho (in-place)
void rotateMatrix90Clockwise(std::vector<std::vector<int> >& mat) {
    int n = static_cast<int>(mat.size());
    if (n <= 1) {
        return;
    }

    // Buoc 1: Chuyen vi ma tran (hoan doi mat[i][j] va mat[j][i])
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            std::swap(mat[i][j], mat[j][i]);
        }
    }

    // Buoc 2: Dao nguoc tung hang cua ma tran
    for (int i = 0; i < n; ++i) {
        std::reverse(mat[i].begin(), mat[i].end());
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
    rotateMatrix90Clockwise(mat);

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
    // Test 1: Ma tran vuong 4x4 chuan
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 2, 3, 4});
    in1.push_back(std::vector<int>{5, 6, 7, 8});
    in1.push_back(std::vector<int>{9, 10, 11, 12});
    in1.push_back(std::vector<int>{13, 14, 15, 16});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{13, 9, 5, 1});
    exp1.push_back(std::vector<int>{14, 10, 6, 2});
    exp1.push_back(std::vector<int>{15, 11, 7, 3});
    exp1.push_back(std::vector<int>{16, 12, 8, 4});
    runTest(1, in1, exp1);

    // Test 2: Ma tran 3x3 co so am va so trung lap
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{-1, 2, 2});
    in2.push_back(std::vector<int>{0, 5, -3});
    in2.push_back(std::vector<int>{4, -3, 9});

    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{4, 0, -1});
    exp2.push_back(std::vector<int>{-3, 5, 2});
    exp2.push_back(std::vector<int>{9, -3, 2});
    runTest(2, in2, exp2);

    // Test 3: Truong hop bien 1x1 va ma tran rong
    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{42});
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{42});
    runTest(3, in3, exp3);

    std::vector<std::vector<int> > in4;
    std::vector<std::vector<int> > exp4;
    runTest(4, in4, exp4);

    std::cout << "All tests passed!\n";
    return 0;
}

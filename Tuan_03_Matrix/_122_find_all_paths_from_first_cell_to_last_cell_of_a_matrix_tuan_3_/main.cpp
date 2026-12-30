#include <cassert>
#include <iostream>
#include <vector>

// Ham de quy quay lui tim tat ca duong di tu (i, j) den (rows - 1, cols - 1)
void findPathsHelper(const std::vector<std::vector<int> >& mat,
                     int i,
                     int j,
                     std::vector<int>& currentPath,
                     std::vector<std::vector<int> >& allPaths) {
    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    currentPath.push_back(mat[i][j]);

    // Truong hop co so: da den o cuoi cung (rows - 1, cols - 1)
    if (i == rows - 1 && j == cols - 1) {
        allPaths.push_back(currentPath);
        currentPath.pop_back();
        return;
    }

    // Chi duoc di xuong (i + 1, j) hoac sang phai (i, j + 1)
    if (i + 1 < rows) {
        findPathsHelper(mat, i + 1, j, currentPath, allPaths);
    }
    if (j + 1 < cols) {
        findPathsHelper(mat, i, j + 1, currentPath, allPaths);
    }

    // Quay lui: bo phan tu hien tai khoi duong di
    currentPath.pop_back();
}

std::vector<std::vector<int> > findAllPaths(const std::vector<std::vector<int> >& mat) {
    std::vector<std::vector<int> > allPaths;
    if (mat.empty() || mat[0].empty()) {
        return allPaths;
    }

    std::vector<int> currentPath;
    findPathsHelper(mat, 0, 0, currentPath, allPaths);
    return allPaths;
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

void printPaths(const std::vector<std::vector<int> >& paths) {
    if (paths.empty()) {
        std::cout << "  []\n";
        return;
    }
    for (size_t i = 0; i < paths.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < paths[i].size(); ++j) {
            std::cout << paths[i][j] << (j + 1 < paths[i].size() ? " -> " : "");
        }
        std::cout << "]\n";
    }
}

void runTest(int id,
             const std::vector<std::vector<int> >& input,
             const std::vector<std::vector<int> >& expected) {
    std::vector<std::vector<int> > out = findAllPaths(input);

    std::cout << "Test " << id << ":\n";
    std::cout << "Input:\n";
    printMatrix(input);
    std::cout << "Output:\n";
    printPaths(out);
    std::cout << "Expected:\n";
    printPaths(expected);
    std::cout << "\n";

    assert(out == expected);
}

int main() {
    // Test 1: Ma tran 3x3 chuan (co C(4, 2) = 6 duong di)
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 2, 3});
    in1.push_back(std::vector<int>{4, 5, 6});
    in1.push_back(std::vector<int>{7, 8, 9});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{1, 4, 7, 8, 9});
    exp1.push_back(std::vector<int>{1, 4, 5, 8, 9});
    exp1.push_back(std::vector<int>{1, 4, 5, 6, 9});
    exp1.push_back(std::vector<int>{1, 2, 5, 8, 9});
    exp1.push_back(std::vector<int>{1, 2, 5, 6, 9});
    exp1.push_back(std::vector<int>{1, 2, 3, 6, 9});
    runTest(1, in1, exp1);

    // Test 2: Ma tran 2x3 co so am va so trung lap
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{-1, 0, 2});
    in2.push_back(std::vector<int>{0, 5, -1});

    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{-1, 0, 5, -1});
    exp2.push_back(std::vector<int>{-1, 0, 5, -1});
    exp2.push_back(std::vector<int>{-1, 0, 2, -1});
    runTest(2, in2, exp2);

    // Test 3: Truong hop bien 1x1 va ma tran rong
    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{7});
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{7});
    runTest(3, in3, exp3);

    std::vector<std::vector<int> > in4;
    std::vector<std::vector<int> > exp4;
    runTest(4, in4, exp4);

    std::cout << "All tests passed!\n";
    return 0;
}

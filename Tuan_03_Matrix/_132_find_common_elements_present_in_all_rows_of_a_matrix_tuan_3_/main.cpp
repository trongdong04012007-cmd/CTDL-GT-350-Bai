#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// Tim cac phan tu chung co mat trong tat ca cac hang cua ma tran da sap xep theo tung hang
// Su dung ky thuat M con tro (khong can bang bam)
std::vector<int> findCommonInSortedRows(const std::vector<std::vector<int>>& mat) {
    std::vector<int> result;
    if (mat.empty()) {
        return result;
    }

    int rows = (int)mat.size();
    for (int i = 0; i < rows; ++i) {
        if (mat[i].empty()) {
            return result;
        }
    }

    // Mang con tro col[i] chi vi tri cot hien tai dang xet o hang i
    std::vector<int> col(rows, 0);

    while (true) {
        // Tim gia tri lon nhat trong so cac phan tu hien tai ma cac con tro dang tro toi
        int currMax = mat[0][col[0]];
        for (int i = 1; i < rows; ++i) {
            if (mat[i][col[i]] > currMax) {
                currMax = mat[i][col[i]];
            }
        }

        bool allEqual = true;
        bool reachedEnd = false;

        // Tang con tro o moi hang cho den khi gia tri >= currMax
        for (int i = 0; i < rows; ++i) {
            while (col[i] < (int)mat[i].size() && mat[i][col[i]] < currMax) {
                ++col[i];
            }
            if (col[i] >= (int)mat[i].size()) {
                reachedEnd = true;
                break;
            }
            if (mat[i][col[i]] != currMax) {
                allEqual = false;
            }
        }

        if (reachedEnd) {
            break;
        }

        // Neu tat ca cac hang deu dang tro toi gia tri bang currMax -> day la phan tu chung
        if (allEqual) {
            result.push_back(currMax);
            // Bo qua cac ban sao trung lap cua currMax o moi hang
            for (int i = 0; i < rows; ++i) {
                while (col[i] < (int)mat[i].size() && mat[i][col[i]] == currMax) {
                    ++col[i];
                }
                if (col[i] >= (int)mat[i].size()) {
                    reachedEnd = true;
                }
            }
            if (reachedEnd) {
                break;
            }
        }
    }

    return result;
}

void printMatrix(const std::vector<std::vector<int>>& mat) {
    std::cout << "[";
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "[";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? ", " : "");
        }
        std::cout << "]" << (i + 1 < mat.size() ? ", " : "");
    }
    std::cout << "]";
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran da sap xep theo hang co nhieu phan tu chung
    {
        std::vector<std::vector<int>> mat = {
            {1, 2, 3, 4, 5},
            {2, 4, 5, 8, 10},
            {3, 5, 7, 9, 11},
            {1, 3, 5, 7, 9}
        };
        std::vector<int> expected = {5};
        std::vector<int> output = findCommonInSortedRows(mat);

        std::cout << "Test 1\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Ma tran co phan tu am va trung lap trong cung hang
    {
        std::vector<std::vector<int>> mat = {
            {-10, -5, -5, 0, 2, 7},
            {-5, 0, 2, 2, 7, 9},
            {-20, -5, 0, 2, 2, 15}
        };
        std::vector<int> expected = {-5, 0, 2};
        std::vector<int> output = findCommonInSortedRows(mat);

        std::cout << "Test 2\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Ma tran khong co phan tu chung nao
    {
        std::vector<std::vector<int>> mat = {
            {1, 4, 7},
            {2, 5, 8},
            {3, 6, 9}
        };
        std::vector<int> expected;
        std::vector<int> output = findCommonInSortedRows(mat);

        std::cout << "Test 3\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 4: Ma tran 1 hang co phan tu trung lap
    {
        std::vector<std::vector<int>> mat = {
            {1, 1, 2, 3, 3, 3}
        };
        std::vector<int> expected = {1, 2, 3};
        std::vector<int> output = findCommonInSortedRows(mat);

        std::cout << "Test 4\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

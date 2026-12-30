#include <cassert>
#include <iostream>
#include <vector>

// Lay danh sach cac duong cheo co he so goc duong (di tu duoi-trai len tren-phai)
std::vector<std::vector<int> > getPositiveSlopeDiagonals(
    const std::vector<std::vector<int> >& mat) {
    std::vector<std::vector<int> > diagonals;
    if (mat.empty() || mat[0].empty()) {
        return diagonals;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    // Tong so duong cheo la rows + cols - 1, tuong ung voi tong chi so r + c = s
    for (int s = 0; s <= rows + cols - 2; ++s) {
        std::vector<int> diag;
        // Xac dinh diem bat dau o phia duoi-trai cua duong cheo s
        int r = (s < rows) ? s : (rows - 1);
        int c = s - r;

        while (r >= 0 && c < cols) {
            diag.push_back(mat[r][c]);
            --r;
            ++c;
        }
        diagonals.push_back(diag);
    }

    return diagonals;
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

void printDiagonals(const std::vector<std::vector<int> >& diags) {
    if (diags.empty()) {
        std::cout << "  []\n";
        return;
    }
    for (size_t i = 0; i < diags.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < diags[i].size(); ++j) {
            std::cout << diags[i][j] << (j + 1 < diags[i].size() ? ", " : "");
        }
        std::cout << "]\n";
    }
}

void runTest(int id,
             const std::vector<std::vector<int> >& input,
             const std::vector<std::vector<int> >& expected) {
    std::vector<std::vector<int> > out = getPositiveSlopeDiagonals(input);

    std::cout << "Test " << id << ":\n";
    std::cout << "Input:\n";
    printMatrix(input);
    std::cout << "Output:\n";
    printDiagonals(out);
    std::cout << "Expected:\n";
    printDiagonals(expected);
    std::cout << "\n";

    assert(out == expected);
}

int main() {
    // Test 1: Ma tran vuong 5x5 chuan
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 2, 3, 4, 5});
    in1.push_back(std::vector<int>{2, 3, 4, 5, 6});
    in1.push_back(std::vector<int>{3, 4, 5, 6, 7});
    in1.push_back(std::vector<int>{4, 5, 6, 7, 8});
    in1.push_back(std::vector<int>{5, 6, 7, 8, 9});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{1});
    exp1.push_back(std::vector<int>{2, 2});
    exp1.push_back(std::vector<int>{3, 3, 3});
    exp1.push_back(std::vector<int>{4, 4, 4, 4});
    exp1.push_back(std::vector<int>{5, 5, 5, 5, 5});
    exp1.push_back(std::vector<int>{6, 6, 6, 6});
    exp1.push_back(std::vector<int>{7, 7, 7});
    exp1.push_back(std::vector<int>{8, 8});
    exp1.push_back(std::vector<int>{9});
    runTest(1, in1, exp1);

    // Test 2: Ma tran hinh chu nhat 2x4 co so am
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{-1, 2, -3, 4});
    in2.push_back(std::vector<int>{5, -6, 7, 8});

    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{-1});
    exp2.push_back(std::vector<int>{5, 2});
    exp2.push_back(std::vector<int>{-6, -3});
    exp2.push_back(std::vector<int>{7, 4});
    exp2.push_back(std::vector<int>{8});
    runTest(2, in2, exp2);

    // Test 3: Truong hop bien 1x1
    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{99});
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{99});
    runTest(3, in3, exp3);

    std::cout << "All tests passed!\n";
    return 0;
}

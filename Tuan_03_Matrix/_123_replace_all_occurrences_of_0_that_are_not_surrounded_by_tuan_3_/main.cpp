#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// Thay the tat ca so 0 khong bi bao quanh boi so 1 (tuc noi voi bien theo 8 huong) thanh 1
void replaceUnsurroundedZeros(std::vector<std::vector<int> >& mat) {
    if (mat.empty() || mat[0].empty()) {
        return;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    // 8 huong lan can (ke ca duong cheo)
    const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    std::queue<std::pair<int, int> > q;

    // Dua tat ca cac o 0 tren 4 canh bien vao hang doi va doi ngay thanh 1
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            bool onBorder = (i == 0 || i == rows - 1 || j == 0 || j == cols - 1);
            if (onBorder && mat[i][j] == 0) {
                mat[i][j] = 1;
                q.push(std::make_pair(i, j));
            }
        }
    }

    // BFS loang tu cac o bien de tim moi o 0 khong bi bao quanh boi 1
    while (!q.empty()) {
        std::pair<int, int> cur = q.front();
        q.pop();

        for (int d = 0; d < 8; ++d) {
            int nr = cur.first + dr[d];
            int nc = cur.second + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && mat[nr][nc] == 0) {
                mat[nr][nc] = 1;
                q.push(std::make_pair(nr, nc));
            }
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
    replaceUnsurroundedZeros(mat);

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
    // Test 1: Ma tran nhi phan co ca 0 bi bao quanh lan 0 noi voi bien (ca theo duong cheo)
    std::vector<std::vector<int> > in1;
    in1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 1, 1, 0, 1});
    in1.push_back(std::vector<int>{1, 0, 0, 1, 1, 0, 1, 1, 1, 1});
    in1.push_back(std::vector<int>{1, 0, 0, 1, 1, 1, 1, 1, 1, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 1, 1, 0, 1});
    in1.push_back(std::vector<int>{0, 0, 1, 1, 0, 0, 0, 1, 1, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 0, 1, 1});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 0, 1, 0});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 1, 1, 1, 0});
    in1.push_back(std::vector<int>{0, 1, 1, 0, 1, 1, 0, 1, 1, 0});
    in1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 1, 1, 1});

    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 0, 0, 1, 1, 1, 1, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 0, 0, 1, 1, 1, 1, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 1, 1, 0, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 0, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 0, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 0, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 0, 0, 1, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 0, 1, 1, 0, 1, 1, 1});
    exp1.push_back(std::vector<int>{1, 1, 1, 1, 1, 1, 1, 1, 1, 1});
    runTest(1, in1, exp1);

    // Test 2: Chuoi 0 noi voi bien theo duong cheo (8 huong)
    std::vector<std::vector<int> > in2;
    in2.push_back(std::vector<int>{0, 1, 1, 1});
    in2.push_back(std::vector<int>{1, 0, 1, 1});
    in2.push_back(std::vector<int>{1, 1, 0, 1});
    in2.push_back(std::vector<int>{1, 1, 1, 1});

    std::vector<std::vector<int> > exp2;
    exp2.push_back(std::vector<int>{1, 1, 1, 1});
    exp2.push_back(std::vector<int>{1, 1, 1, 1});
    exp2.push_back(std::vector<int>{1, 1, 1, 1});
    exp2.push_back(std::vector<int>{1, 1, 1, 1});
    runTest(2, in2, exp2);

    // Test 3: Truong hop bien 1x1 chua 0 va ma tran 3x3 bao quanh kin
    std::vector<std::vector<int> > in3;
    in3.push_back(std::vector<int>{0});
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{1});
    runTest(3, in3, exp3);

    std::vector<std::vector<int> > in4;
    in4.push_back(std::vector<int>{1, 1, 1});
    in4.push_back(std::vector<int>{1, 0, 1});
    in4.push_back(std::vector<int>{1, 1, 1});
    std::vector<std::vector<int> > exp4 = in4;
    runTest(4, in4, exp4);

    std::cout << "All tests passed!\n";
    return 0;
}

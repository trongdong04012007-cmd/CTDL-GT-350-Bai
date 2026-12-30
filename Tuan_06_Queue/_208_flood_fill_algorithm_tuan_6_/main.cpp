#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// Thuc hien thuat toan Flood Fill bang BFS (Queue) voi 8 huong ke
void floodFill(std::vector<std::vector<char> >& mat, int sr, int sc, char replacement) {
    if (mat.empty() || mat[0].empty()) {
        return;
    }

    int rows = (int)mat.size();
    int cols = (int)mat[0].size();

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols) {
        return;
    }

    char target = mat[sr][sc];
    // Neu mau moi trung mau cu thi khong can thay doi, tranh lap vo han
    if (target == replacement) {
        return;
    }

    // 8 huong lan can (ngang, doc, cheo)
    const int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    std::queue<std::pair<int, int> > q;
    q.push(std::make_pair(sr, sc));
    mat[sr][sc] = replacement;

    while (!q.empty()) {
        std::pair<int, int> cur = q.front();
        q.pop();

        for (int k = 0; k < 8; ++k) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && mat[nr][nc] == target) {
                mat[nr][nc] = replacement;
                q.push(std::make_pair(nr, nc));
            }
        }
    }
}

void printMatrix(const std::vector<std::vector<char> >& mat) {
    for (size_t i = 0; i < mat.size(); ++i) {
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? " " : "");
        }
        std::cout << "\n";
    }
}

int main() {
    // Test 1: Truong hop co ban voi ma tran ky tu 10x10 (to mau vung 'X' thanh 'C')
    {
        std::vector<std::vector<char> > mat = {
            {'Y', 'Y', 'Y', 'G', 'G', 'G', 'G', 'G', 'G', 'G'},
            {'Y', 'Y', 'Y', 'Y', 'Y', 'Y', 'G', 'X', 'X', 'X'},
            {'G', 'G', 'G', 'G', 'G', 'G', 'G', 'X', 'X', 'X'},
            {'W', 'W', 'W', 'W', 'W', 'G', 'G', 'G', 'G', 'X'},
            {'W', 'R', 'R', 'R', 'R', 'R', 'G', 'X', 'X', 'X'},
            {'W', 'W', 'W', 'R', 'R', 'G', 'G', 'X', 'X', 'X'},
            {'W', 'B', 'W', 'R', 'R', 'R', 'R', 'R', 'R', 'X'},
            {'W', 'B', 'B', 'B', 'B', 'W', 'W', 'X', 'X', 'X'},
            {'W', 'B', 'B', 'X', 'B', 'B', 'B', 'B', 'X', 'X'},
            {'W', 'B', 'B', 'X', 'X', 'X', 'X', 'X', 'X', 'X'}
        };

        std::vector<std::vector<char> > expected = {
            {'Y', 'Y', 'Y', 'G', 'G', 'G', 'G', 'G', 'G', 'G'},
            {'Y', 'Y', 'Y', 'Y', 'Y', 'Y', 'G', 'C', 'C', 'C'},
            {'G', 'G', 'G', 'G', 'G', 'G', 'G', 'C', 'C', 'C'},
            {'W', 'W', 'W', 'W', 'W', 'G', 'G', 'G', 'G', 'C'},
            {'W', 'R', 'R', 'R', 'R', 'R', 'G', 'C', 'C', 'C'},
            {'W', 'W', 'W', 'R', 'R', 'G', 'G', 'C', 'C', 'C'},
            {'W', 'B', 'W', 'R', 'R', 'R', 'R', 'R', 'R', 'C'},
            {'W', 'B', 'B', 'B', 'B', 'W', 'W', 'C', 'C', 'C'},
            {'W', 'B', 'B', 'C', 'B', 'B', 'B', 'B', 'C', 'C'},
            {'W', 'B', 'B', 'C', 'C', 'C', 'C', 'C', 'C', 'C'}
        };

        std::cout << "Test 1: 10x10 matrix flood fill at (3, 9) with 'C'\n";
        floodFill(mat, 3, 9, 'C');
        std::cout << "Output:\n";
        printMatrix(mat);
        assert(mat == expected);
        std::cout << "Expected matched!\n\n";
    }

    // Test 2: Truong hop mau thay the trung voi mau goc va ma tran 1x1
    {
        std::vector<std::vector<char> > mat = {{'A'}};
        std::vector<std::vector<char> > expectedSame = {{'A'}};
        std::vector<std::vector<char> > expectedNew = {{'Z'}};

        std::cout << "Test 2: 1x1 matrix, same color then new color\n";
        floodFill(mat, 0, 0, 'A');
        assert(mat == expectedSame);
        floodFill(mat, 0, 0, 'Z');
        std::cout << "Output: " << mat[0][0] << ", Expected: Z\n\n";
        assert(mat == expectedNew);
    }

    // Test 3: Toa do ngoai bien va vung khong lien thong
    {
        std::vector<std::vector<char> > mat = {
            {'1', '0', '1'},
            {'0', '0', '0'},
            {'1', '0', '1'}
        };
        std::vector<std::vector<char> > expected = {
            {'1', '9', '1'},
            {'9', '9', '9'},
            {'1', '9', '1'}
        };

        std::cout << "Test 3: 3x3 matrix out-of-bounds ignored + center fill '0' -> '9'\n";
        floodFill(mat, -1, 0, '9');
        floodFill(mat, 1, 1, '9');
        std::cout << "Output:\n";
        printMatrix(mat);
        assert(mat == expected);
        std::cout << "Expected matched!\n\n";
    }

    std::cout << "All tests passed!\n";
    return 0;
}

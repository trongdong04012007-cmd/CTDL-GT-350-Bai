#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

// Tim so buoc ngan nhat tu (sr, sc) den (dr, dc) trong ma tran.
// Tu o (r, c) co gia tri k = mat[r][c], co the nhay dung k buoc theo 4 huong chinh.
int minStepsWithJumpConstraints(const vector<vector<int> >& mat,
                                  int sr, int sc, int dr, int dc) {
    if (mat.empty() || mat[0].empty()) {
        return -1;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols ||
        dr < 0 || dr >= rows || dc < 0 || dc >= cols) {
        return -1;
    }

    if (sr == dr && sc == dc) {
        return 0;
    }

    static const int dRow[4] = {-1, 1, 0, 0};
    static const int dCol[4] = {0, 0, -1, 1};

    vector<vector<int> > dist(rows, vector<int>(cols, -1));
    queue<pair<int, int> > q;

    dist[sr][sc] = 0;
    q.push(make_pair(sr, sc));

    while (!q.empty()) {
        int r = q.front().first;
        int c = q.front().second;
        q.pop();

        int stepLen = mat[r][c];
        if (stepLen <= 0) {
            continue;
        }

        for (int dir = 0; dir < 4; ++dir) {
            int nr = r + dRow[dir] * stepLen;
            int nc = c + dCol[dir] * stepLen;

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                if (nr == dr && nc == dc) {
                    return dist[nr][nc];
                }
                q.push(make_pair(nr, nc));
            }
        }
    }

    return -1;
}

int main() {
    // Test 1: Ma tran 4x4 di tu (0,0) den (3,3)
    {
        vector<vector<int> > mat(4, vector<int>(4, 0));
        int raw[4][4] = {
            {2, 1, 2, 1},
            {1, 3, 1, 2},
            {2, 1, 1, 2},
            {1, 2, 1, 1}
        };
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                mat[i][j] = raw[i][j];
            }
        }

        // Lo trinh ngan nhat: (0,0) -> (0,2) -> (2,2) -> (3,2) -> (3,3) = 4 buoc
        int out = minStepsWithJumpConstraints(mat, 0, 0, 3, 3);
        int expected = 4;

        cout << "Test 1:\n";
        cout << "  Input: 4x4 matrix, src=(0,0), dest=(3,3)\n";
        cout << "  Output: " << out << "\n";
        cout << "  Expected: " << expected << "\n";
        assert(out == expected);
    }

    // Test 2: Truong hop bien - nguon trung dich va ma tran 1x1
    {
        vector<vector<int> > mat1x1(1, vector<int>(1, 5));
        int out1x1 = minStepsWithJumpConstraints(mat1x1, 0, 0, 0, 0);

        vector<vector<int> > mat3x3(3, vector<int>(3, 1));
        int outSame = minStepsWithJumpConstraints(mat3x3, 1, 2, 1, 2);

        cout << "Test 2:\n";
        cout << "  Input: 1x1 matrix (0,0)->(0,0) and 3x3 matrix (1,2)->(1,2)\n";
        cout << "  Output: mat1x1=" << out1x1 << ", sameCell=" << outSame << "\n";
        cout << "  Expected: mat1x1=0, sameCell=0\n";
        assert(out1x1 == 0);
        assert(outSame == 0);
    }

    // Test 3: Truong hop khong the den dich (buoc nhay vuot bien hoac o gia tri 0)
    {
        vector<vector<int> > matZero(3, vector<int>(3, 1));
        matZero[0][0] = 0;  // Khong the di chuyen khoi (0,0)
        int outZero = minStepsWithJumpConstraints(matZero, 0, 0, 2, 2);

        vector<vector<int> > matOvershoot(3, vector<int>(3, 5));
        int outOvershoot = minStepsWithJumpConstraints(matOvershoot, 0, 0, 2, 2);

        cout << "Test 3:\n";
        cout << "  Input: Blocked start (mat[0][0]=0) and Overshoot 3x3 all 5s\n";
        cout << "  Output: blocked=" << outZero << ", overshoot=" << outOvershoot << "\n";
        cout << "  Expected: blocked=-1, overshoot=-1\n";
        assert(outZero == -1);
        assert(outOvershoot == -1);
    }

    cout << "All tests passed!\n";
    return 0;
}

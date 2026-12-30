#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct KnightNode {
    int x;
    int y;
    int dist;
};

// Tim so buoc di chuyen ngan nhat cua quan Ma tu (sx, sy) den (tx, ty) tren ban co n x n
int minKnightSteps(int n, int sx, int sy, int tx, int ty) {
    if (n <= 0 || sx < 0 || sx >= n || sy < 0 || sy >= n ||
        tx < 0 || tx >= n || ty < 0 || ty >= n) {
        return -1;
    }

    if (sx == tx && sy == ty) {
        return 0;
    }

    // 8 huong di chuyen hop le cua quan Ma
    static const int dx[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    static const int dy[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

    vector<vector<bool> > visited(n, vector<bool>(n, false));
    queue<KnightNode> q;

    visited[sx][sy] = true;
    KnightNode startNode = {sx, sy, 0};
    q.push(startNode);

    while (!q.empty()) {
        KnightNode cur = q.front();
        q.pop();

        for (int i = 0; i < 8; ++i) {
            int nx = cur.x + dx[i];
            int ny = cur.y + dy[i];

            if (nx >= 0 && nx < n && ny >= 0 && ny < n && !visited[nx][ny]) {
                if (nx == tx && ny == ty) {
                    return cur.dist + 1;
                }
                visited[nx][ny] = true;
                KnightNode nextNode = {nx, ny, cur.dist + 1};
                q.push(nextNode);
            }
        }
    }

    return -1;
}

int main() {
    // Test 1: Ban co 8x8 chuan tu goc (0, 7) den goc doi dien (7, 0)
    {
        int n = 8;
        int out = minKnightSteps(n, 0, 7, 7, 0);
        int expected = 6;

        cout << "Test 1:\n";
        cout << "  Input: N=8, src=(0,7), dest=(7,0)\n";
        cout << "  Output: " << out << "\n";
        cout << "  Expected: " << expected << "\n";
        assert(out == expected);
    }

    // Test 2: Ban co 8x8: diem dau trung diem cuoi va o cheo ke nhau (0,0) -> (1,1)
    {
        int outSame = minKnightSteps(8, 3, 3, 3, 3);
        int outDiag = minKnightSteps(8, 0, 0, 1, 1);

        cout << "Test 2:\n";
        cout << "  Input: N=8, (3,3)->(3,3) and (0,0)->(1,1)\n";
        cout << "  Output: same=" << outSame << ", diag=" << outDiag << "\n";
        cout << "  Expected: same=0, diag=4\n";
        assert(outSame == 0);
        assert(outDiag == 4);
    }

    // Test 3: Truong hop khong the di chuyen - tam (1,1) tren ban co 3x3 va toa do ngoai bien
    {
        int outCenter3x3 = minKnightSteps(3, 0, 0, 1, 1);
        int outInvalid = minKnightSteps(8, -1, 0, 7, 7);

        cout << "Test 3:\n";
        cout << "  Input: N=3 (0,0)->(1,1) [unreachable], and out-of-bounds (-1,0)->(7,7)\n";
        cout << "  Output: center3x3=" << outCenter3x3 << ", invalid=" << outInvalid << "\n";
        cout << "  Expected: center3x3=-1, invalid=-1\n";
        assert(outCenter3x3 == -1);
        assert(outInvalid == -1);
    }

    cout << "All tests passed!\n";
    return 0;
}

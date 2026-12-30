#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

// Dem so dao (cac vung so 1 lien thong) trong ma tran nhi phan bang BFS
// Mac dinh eightDirectional = true (xet 8 huong: ngang, doc, cheo)
int countIslands(const vector<vector<int> >& grid, bool eightDirectional = true) {
    if (grid.empty() || grid[0].empty()) {
        return 0;
    }

    int rows = static_cast<int>(grid.size());
    int cols = static_cast<int>(grid[0].size());

    static const int dRow8[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    static const int dCol8[8] = {-1, 0, 1, -1, 1, -1, 0, 1};
    static const int dRow4[4] = {-1, 1, 0, 0};
    static const int dCol4[4] = {0, 0, -1, 1};

    const int* dRow = eightDirectional ? dRow8 : dRow4;
    const int* dCol = eightDirectional ? dCol8 : dCol4;
    int dirCount = eightDirectional ? 8 : 4;

    vector<vector<bool> > visited(rows, vector<bool>(cols, false));
    int islands = 0;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] == 1 && !visited[r][c]) {
                ++islands;
                queue<pair<int, int> > q;
                visited[r][c] = true;
                q.push(make_pair(r, c));

                while (!q.empty()) {
                    int cr = q.front().first;
                    int cc = q.front().second;
                    q.pop();

                    for (int d = 0; d < dirCount; ++d) {
                        int nr = cr + dRow[d];
                        int nc = cc + dCol[d];
                        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                            grid[nr][nc] == 1 && !visited[nr][nc]) {
                            visited[nr][nc] = true;
                            q.push(make_pair(nr, nc));
                        }
                    }
                }
            }
        }
    }

    return islands;
}

int main() {
    // Test 1: Ma tran 5x5 co nhieu dao (kiem tra ca che do 8 huong va 4 huong)
    {
        int raw[5][5] = {
            {1, 1, 0, 0, 0},
            {0, 1, 0, 0, 1},
            {1, 0, 0, 1, 1},
            {0, 0, 0, 0, 0},
            {1, 0, 1, 0, 1}
        };
        vector<vector<int> > grid(5, vector<int>(5, 0));
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                grid[i][j] = raw[i][j];
            }
        }

        int out8 = countIslands(grid, true);
        int out4 = countIslands(grid, false);

        cout << "Test 1:\n";
        cout << "  Input: 5x5 binary grid\n";
        cout << "  Output: 8-dir=" << out8 << ", 4-dir=" << out4 << "\n";
        cout << "  Expected: 8-dir=5, 4-dir=6\n";
        assert(out8 == 5);
        assert(out4 == 6);
    }

    // Test 2: Truong hop bien - ma tran rong, toan 0 (nuoc), va toan 1 (dat lien)
    {
        vector<vector<int> > emptyGrid;
        vector<vector<int> > allWater(3, vector<int>(4, 0));
        vector<vector<int> > allLand(3, vector<int>(4, 1));

        int outEmpty = countIslands(emptyGrid);
        int outWater = countIslands(allWater);
        int outLand = countIslands(allLand);

        cout << "Test 2:\n";
        cout << "  Input: Empty grid, 3x4 all-water (0s), 3x4 all-land (1s)\n";
        cout << "  Output: empty=" << outEmpty << ", water=" << outWater
             << ", land=" << outLand << "\n";
        cout << "  Expected: empty=0, water=0, land=1\n";
        assert(outEmpty == 0);
        assert(outWater == 0);
        assert(outLand == 1);
    }

    // Test 3: Ma tran ban co 3x3 (checkerboard) va ma tran 1x1
    {
        int raw[3][3] = {
            {1, 0, 1},
            {0, 1, 0},
            {1, 0, 1}
        };
        vector<vector<int> > checker(3, vector<int>(3, 0));
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                checker[i][j] = raw[i][j];
            }
        }

        vector<vector<int> > oneLand(1, vector<int>(1, 1));
        int outChecker8 = countIslands(checker, true);
        int outChecker4 = countIslands(checker, false);
        int outOne = countIslands(oneLand, true);

        cout << "Test 3:\n";
        cout << "  Input: 3x3 checkerboard and 1x1 land\n";
        cout << "  Output: checker8=" << outChecker8 << ", checker4=" << outChecker4
             << ", oneLand=" << outOne << "\n";
        cout << "  Expected: checker8=1, checker4=5, oneLand=1\n";
        assert(outChecker8 == 1);
        assert(outChecker4 == 5);
        assert(outOne == 1);
    }

    cout << "All tests passed!\n";
    return 0;
}

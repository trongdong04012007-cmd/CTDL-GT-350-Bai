#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

struct Cell {
    int r;
    int c;
    int dist;
};

// Thuat toan Lee (BFS) tim duong di ngan nhat trong me cung tu (sr, sc) den (dr, dc)
int leeShortestPath(const std::vector<std::vector<int> >& maze, int sr, int sc, int dr, int dc) {
    if (maze.empty() || maze[0].empty()) {
        return -1;
    }

    int rows = (int)maze.size();
    int cols = (int)maze[0].size();

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols ||
        dr < 0 || dr >= rows || dc < 0 || dc >= cols) {
        return -1;
    }

    if (maze[sr][sc] == 0 || maze[dr][dc] == 0) {
        return -1;
    }

    if (sr == dr && sc == dc) {
        return 0;
    }

    std::vector<std::vector<bool> > visited(rows, std::vector<bool>(cols, false));
    std::queue<Cell> q;

    visited[sr][sc] = true;
    Cell startCell = {sr, sc, 0};
    q.push(startCell);

    // 4 huong di chuyen: len, trai, phai, xuong
    const int rowDir[4] = {-1, 0, 0, 1};
    const int colDir[4] = {0, -1, 1, 0};

    while (!q.empty()) {
        Cell cur = q.front();
        q.pop();

        for (int k = 0; k < 4; ++k) {
            int nr = cur.r + rowDir[k];
            int nc = cur.c + colDir[k];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze[nr][nc] == 1 && !visited[nr][nc]) {
                if (nr == dr && nc == dc) {
                    return cur.dist + 1;
                }
                visited[nr][nc] = true;
                Cell nextCell = {nr, nc, cur.dist + 1};
                q.push(nextCell);
            }
        }
    }

    return -1;
}

int main() {
    // Test 1: Me cung 10x10 kinh dien (Lee algorithm)
    {
        std::vector<std::vector<int> > maze = {
            {1, 1, 1, 1, 1, 0, 0, 1, 1, 1},
            {0, 1, 1, 1, 1, 1, 0, 1, 0, 1},
            {0, 0, 1, 0, 1, 1, 1, 0, 0, 1},
            {1, 0, 1, 1, 1, 0, 1, 1, 0, 1},
            {0, 0, 0, 1, 0, 0, 0, 1, 0, 1},
            {1, 0, 1, 1, 1, 0, 0, 1, 1, 0},
            {0, 0, 0, 0, 1, 0, 0, 1, 0, 1},
            {0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
            {1, 1, 1, 1, 1, 0, 0, 1, 1, 1},
            {0, 0, 1, 0, 0, 1, 1, 0, 0, 1}
        };
        int res = leeShortestPath(maze, 0, 0, 7, 5);
        int expected = 12;
        std::cout << "Test 1: 10x10 maze from (0, 0) to (7, 5)\n";
        std::cout << "Output: " << res << ", Expected: " << expected << "\n\n";
        assert(res == expected);
    }

    // Test 2: Diem dich bi chan hoac khong co duong di
    {
        std::vector<std::vector<int> > maze = {
            {1, 0, 1},
            {1, 0, 1},
            {1, 0, 1}
        };
        int res = leeShortestPath(maze, 0, 0, 2, 2);
        int expected = -1;
        std::cout << "Test 2: 3x3 maze with blocking wall\n";
        std::cout << "Output: " << res << ", Expected: " << expected << "\n\n";
        assert(res == expected);
    }

    // Test 3: Diem bat dau trung diem ket thuc va truong hop nguon la tuong
    {
        std::vector<std::vector<int> > maze = {
            {1, 1},
            {0, 1}
        };
        int resSame = leeShortestPath(maze, 0, 0, 0, 0);
        int resBlocked = leeShortestPath(maze, 1, 0, 1, 1);
        std::cout << "Test 3: Same cell (0,0)->(0,0) = " << resSame
                  << ", Blocked source (1,0)->(1,1) = " << resBlocked << "\n\n";
        assert(resSame == 0);
        assert(resBlocked == -1);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

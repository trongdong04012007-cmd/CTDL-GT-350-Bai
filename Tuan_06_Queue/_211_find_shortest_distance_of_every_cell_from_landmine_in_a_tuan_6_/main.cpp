#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// Tinh khoang cach ngan nhat tu moi o 'O' den qua min 'M' gan nhat.
// Quy uoc: 'M' -> 0, 'X' (tuong) -> -1, 'O' khong toi duoc min nao -> -1.
std::vector<std::vector<int> > shortestDistanceFromLandmine(const std::vector<std::vector<char> >& maze) {
    if (maze.empty() || maze[0].empty()) {
        return std::vector<std::vector<int> >();
    }

    int rows = (int)maze.size();
    int cols = (int)maze[0].size();
    std::vector<std::vector<int> > dist(rows, std::vector<int>(cols, -1));
    std::queue<std::pair<int, int> > q;

    // Dua tat ca cac o chua min ('M') vao hang doi voi khoang cach ban dau = 0
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (maze[r][c] == 'M') {
                dist[r][c] = 0;
                q.push(std::make_pair(r, c));
            }
        }
    }

    // 4 huong di chuyen
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    // BFS da nguon lan toa tu cac qua min ra cac o mo ('O')
    while (!q.empty()) {
        std::pair<int, int> cur = q.front();
        q.pop();

        for (int k = 0; k < 4; ++k) {
            int nr = cur.first + dr[k];
            int nc = cur.second + dc[k];

            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                maze[nr][nc] == 'O' && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[cur.first][cur.second] + 1;
                q.push(std::make_pair(nr, nc));
            }
        }
    }

    return dist;
}

void printDistMatrix(const std::vector<std::vector<int> >& dist) {
    for (size_t i = 0; i < dist.size(); ++i) {
        for (size_t j = 0; j < dist[i].size(); ++j) {
            std::cout << dist[i][j] << (j + 1 < dist[i].size() ? "\t" : "");
        }
        std::cout << "\n";
    }
}

int main() {
    // Test 1: Me cung 6x5 kinh dien voi 'O', 'M', 'X'
    {
        std::vector<std::vector<char> > maze = {
            {'O', 'M', 'O', 'O', 'X'},
            {'O', 'X', 'X', 'O', 'M'},
            {'O', 'O', 'O', 'O', 'O'},
            {'O', 'X', 'X', 'X', 'O'},
            {'O', 'O', 'M', 'O', 'O'},
            {'O', 'X', 'X', 'M', 'O'}
        };

        std::vector<std::vector<int> > expected = {
            {1, 0, 1, 2, -1},
            {2, -1, -1, 1, 0},
            {3, 4, 3, 2, 1},
            {3, -1, -1, -1, 2},
            {2, 1, 0, 1, 2},
            {3, -1, -1, 0, 1}
        };

        std::vector<std::vector<int> > out = shortestDistanceFromLandmine(maze);
        std::cout << "Test 1: 6x5 maze with landmines\n";
        printDistMatrix(out);
        std::cout << "\n";
        assert(out == expected);
    }

    // Test 2: Me cung khong co qua min nao
    {
        std::vector<std::vector<char> > maze = {
            {'O', 'O'},
            {'X', 'O'}
        };
        std::vector<std::vector<int> > expected = {
            {-1, -1},
            {-1, -1}
        };

        std::vector<std::vector<int> > out = shortestDistanceFromLandmine(maze);
        std::cout << "Test 2: 2x2 maze with no landmines\n";
        printDistMatrix(out);
        std::cout << "\n";
        assert(out == expected);
    }

    // Test 3: O 'O' bi co lap hoan toan boi tuong 'X'
    {
        std::vector<std::vector<char> > maze = {
            {'M', 'X', 'O'},
            {'X', 'X', 'X'},
            {'O', 'O', 'M'}
        };
        std::vector<std::vector<int> > expected = {
            {0, -1, -1},
            {-1, -1, -1},
            {2, 1, 0}
        };

        std::vector<std::vector<int> > out = shortestDistanceFromLandmine(maze);
        std::cout << "Test 3: 3x3 maze with isolated open cell\n";
        printDistMatrix(out);
        std::cout << "\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

// Cau truc luu toa do o va so buoc di chuyen tu cot dau tien
struct Cell {
    int r;
    int c;
    int dist;
};

// Tim duong di ngan nhat an toan tu bat ky o nao o cot 0 toi cot cuoi cung
// Quy uoc: 0 la cam bien (chan o do va 8 o lan can), 1 la o trong
int findShortestSafeRoute(const std::vector<std::vector<int> >& field) {
    if (field.empty() || field[0].empty()) {
        return -1;
    }

    int rows = (int)field.size();
    int cols = (int)field[0].size();

    // Danh dau cac o an toan (true = an toan, false = nguy hiem)
    std::vector<std::vector<bool> > safe(rows, std::vector<bool>(cols, true));

    // 8 huong lan can quanh moi cam bien (ngang, doc, cheo)
    const int sr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
    const int sc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (field[r][c] == 0) {
                safe[r][c] = false;
                for (int d = 0; d < 8; ++d) {
                    int nr = r + sr[d];
                    int nc = c + sc[d];
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                        safe[nr][nc] = false;
                    }
                }
            }
        }
    }

    // BFS da nguon bat dau tu tat ca cac o an toan o cot dau tien (c = 0)
    std::queue<Cell> q;
    std::vector<std::vector<bool> > visited(rows, std::vector<bool>(cols, false));

    for (int r = 0; r < rows; ++r) {
        if (safe[r][0]) {
            if (cols == 1) {
                return 0;
            }
            Cell start;
            start.r = r;
            start.c = 0;
            start.dist = 0;
            q.push(start);
            visited[r][0] = true;
        }
    }

    // 4 huong di chuyen hop le: len, xuong, trai, phai
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        Cell cur = q.front();
        q.pop();

        for (int d = 0; d < 4; ++d) {
            int nr = cur.r + dr[d];
            int nc = cur.c + dc[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                safe[nr][nc] && !visited[nr][nc]) {
                if (nc == cols - 1) {
                    return cur.dist + 1;
                }
                visited[nr][nc] = true;
                Cell nextCell;
                nextCell.r = nr;
                nextCell.c = nc;
                nextCell.dist = cur.dist + 1;
                q.push(nextCell);
            }
        }
    }

    return -1;
}

int main() {
    // Test 1: Luoi 7x6 voi nhieu cam bien buoc phai di vong
    std::vector<std::vector<int> > field1(7, std::vector<int>(6, 1));
    field1[0][4] = 0;
    field1[2][0] = 0;
    field1[4][1] = 0;
    field1[6][4] = 0;
    int out1 = findShortestSafeRoute(field1);
    int exp1 = 7;
    std::cout << "Test 1 | Input: 7x6 grid with sensors at (0,4),(2,0),(4,1),(6,4)"
              << " | Output: " << out1 << " | Expected: " << exp1 << std::endl;
    assert(out1 == exp1);

    // Test 2: Cam bien o giua luoi 3x3 chan toan bo loi di
    std::vector<std::vector<int> > field2(3, std::vector<int>(3, 1));
    field2[1][1] = 0;
    int out2 = findShortestSafeRoute(field2);
    int exp2 = -1;
    std::cout << "Test 2 | Input: 3x3 grid with center sensor (1,1)"
              << " | Output: " << out2 << " | Expected: " << exp2 << std::endl;
    assert(out2 == exp2);

    // Test 3: Truong hop bien - luoi 1x1 an toan
    std::vector<std::vector<int> > field3(1, std::vector<int>(1, 1));
    int out3 = findShortestSafeRoute(field3);
    int exp3 = 0;
    std::cout << "Test 3 | Input: 1x1 safe grid [[1]]"
              << " | Output: " << out3 << " | Expected: " << exp3 << std::endl;
    assert(out3 == exp3);

    // Test 4: Luoi 4x4 co cam bien o goc (0,0)
    std::vector<std::vector<int> > field4(4, std::vector<int>(4, 1));
    field4[0][0] = 0;
    int out4 = findShortestSafeRoute(field4);
    int exp4 = 3;
    std::cout << "Test 4 | Input: 4x4 grid with sensor at (0,0)"
              << " | Output: " << out4 << " | Expected: " << exp4 << std::endl;
    assert(out4 == exp4);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

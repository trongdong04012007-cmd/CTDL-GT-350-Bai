#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

// Tim lo trinh ngan nhat tren ban phim ma tran cua thiet bi de tao ra chuoi str
// Cac buoc di chuyen: 'U' (Len), 'D' (Xuong), 'L' (Trai), 'R' (Phai), '!' (Bam chon OK)
// O mang ky tu ' ' duoc xem la o trong khong the di qua
std::string findShortestRoute(const std::vector<std::string>& grid, const std::string& target) {
    if (grid.empty() || grid[0].empty() || target.empty()) {
        return "";
    }

    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    std::string route;

    // Vi tri xuat phat ban dau la (0, 0)
    int curR = 0;
    int curC = 0;

    // 4 huong di chuyen: Up, Down, Left, Right
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    const char dirChar[4] = {'U', 'D', 'L', 'R'};

    for (size_t idx = 0; idx < target.size(); ++idx) {
        char ch = target[idx];

        // Neu ky tu can go dang nam ngay tai vi tri con tro hien tai
        if (grid[curR][curC] == ch) {
            route.push_back('!');
            continue;
        }

        // Su dung BFS tim duong di ngan nhat tu (curR, curC) toi o chua ky tu ch
        std::vector<std::vector<int>> parentDir(rows, std::vector<int>(cols, -1));
        std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
        std::queue<std::pair<int, int>> q;

        q.push(std::make_pair(curR, curC));
        visited[curR][curC] = true;

        int targetR = -1;
        int targetC = -1;

        while (!q.empty()) {
            std::pair<int, int> curr = q.front();
            q.pop();
            int r = curr.first;
            int c = curr.second;

            if (grid[r][c] == ch) {
                targetR = r;
                targetC = c;
                break;
            }

            for (int d = 0; d < 4; ++d) {
                int nr = r + dr[d];
                int nc = c + dc[d];
                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                    !visited[nr][nc] && grid[nr][nc] != ' ') {
                    visited[nr][nc] = true;
                    parentDir[nr][nc] = d;
                    q.push(std::make_pair(nr, nc));
                }
            }
        }

        // Truong hop ky tu khong ton tai hoac khong the di toi trong ma tran
        if (targetR == -1) {
            return "";
        }

        // Truy vet nguoc tu dich ve (curR, curC) de lay chuoi buoc di chuyen
        std::string segment;
        int r = targetR;
        int c = targetC;
        while (r != curR || c != curC) {
            int d = parentDir[r][c];
            segment.push_back(dirChar[d]);
            r -= dr[d];
            c -= dc[d];
        }
        std::reverse(segment.begin(), segment.end());

        route += segment;
        route.push_back('!');

        curR = targetR;
        curC = targetC;
    }

    return route;
}

// Dem so buoc di chuyen (khong tinh phim OK '!')
int countMoves(const std::string& route) {
    int moves = 0;
    for (size_t i = 0; i < route.size(); ++i) {
        if (route[i] != '!') {
            ++moves;
        }
    }
    return moves;
}

// Mo phong lai lo trinh tren thiet bi de kiem tra tinh dung dan
std::string simulateRoute(const std::vector<std::string>& grid, const std::string& route) {
    int rows = (int)grid.size();
    int cols = (int)grid[0].size();
    int r = 0;
    int c = 0;
    std::string typed;

    for (size_t i = 0; i < route.size(); ++i) {
        char cmd = route[i];
        if (cmd == 'U') {
            --r;
        } else if (cmd == 'D') {
            ++r;
        } else if (cmd == 'L') {
            --c;
        } else if (cmd == 'R') {
            ++c;
        } else if (cmd == '!') {
            typed.push_back(grid[r][c]);
        }
        assert(r >= 0 && r < rows && c >= 0 && c < cols);
        assert(grid[r][c] != ' ');
    }
    return typed;
}

int main() {
    // Ban phim ma tran chuan 6x5 (A-Z)
    std::vector<std::string> deviceGrid = {
        "ABCDE",
        "FGHIJ",
        "KLMNO",
        "PQRST",
        "UVWXY",
        "Z    "
    };

    // Test 1: Chuoi co ban "TECHIE"
    {
        std::string target = "TECHIE";
        std::string route = findShortestRoute(deviceGrid, target);
        int expectedMoves = 16; // T(3+4) + E(3) + C(2) + H(1) + I(1) + E(1+1) = 16

        std::cout << "Test 1\nInput: \"" << target << "\"\n";
        std::cout << "Output: route = \"" << route << "\", moves = " << countMoves(route) << "\n";
        std::cout << "Expected: moves = " << expectedMoves << ", typed = \"" << target << "\"\n\n";
        assert(countMoves(route) == expectedMoves);
        assert(simulateRoute(deviceGrid, route) == target);
    }

    // Test 2: Chuoi chua 'Z' o hang cuoi co o trong ben canh ("ZEBRA")
    {
        std::string target = "ZEBRA";
        std::string route = findShortestRoute(deviceGrid, target);
        int expectedMoves = 26; // Z(5) + E(5+4) + B(3) + R(3+1) + A(3+2) = 26

        std::cout << "Test 2\nInput: \"" << target << "\"\n";
        std::cout << "Output: route = \"" << route << "\", moves = " << countMoves(route) << "\n";
        std::cout << "Expected: moves = " << expectedMoves << ", typed = \"" << target << "\"\n\n";
        assert(countMoves(route) == expectedMoves);
        assert(simulateRoute(deviceGrid, route) == target);
    }

    // Test 3: Lap ky tu lien tiep va ky tu ngay tai (0, 0) ("AA")
    {
        std::string target = "AA";
        std::string route = findShortestRoute(deviceGrid, target);
        std::string expectedRoute = "!!";

        std::cout << "Test 3\nInput: \"" << target << "\"\n";
        std::cout << "Output: route = \"" << route << "\", moves = " << countMoves(route) << "\n";
        std::cout << "Expected: route = \"" << expectedRoute << "\", moves = 0\n\n";
        assert(route == expectedRoute);
        assert(simulateRoute(deviceGrid, route) == target);
    }

    // Test 4: Chuoi rong (truong hop bien)
    {
        std::string target = "";
        std::string route = findShortestRoute(deviceGrid, target);
        std::string expectedRoute = "";

        std::cout << "Test 4\nInput: \"\"\n";
        std::cout << "Output: route = \"" << route << "\"\n";
        std::cout << "Expected: route = \"" << expectedRoute << "\"\n\n";
        assert(route == expectedRoute);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

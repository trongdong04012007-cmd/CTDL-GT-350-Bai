#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

typedef std::vector<std::pair<int, int> > Path;

// 8 huong di chuyen xung quanh mot o (ngang, doc, cheo)
const int DR[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int DC[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

// DFS quay lui tim tat ca duong di khop voi chuoi word (moi o di qua toi da 1 lan trong 1 duong)
void dfsSearch(const std::vector<std::vector<char> >& mat,
               const std::string& word,
               int r,
               int c,
               size_t idx,
               std::vector<std::vector<bool> >& visited,
               Path& currentPath,
               std::vector<Path>& allPaths) {
    if (mat[r][c] != word[idx]) {
        return;
    }

    visited[r][c] = true;
    currentPath.push_back(std::make_pair(r, c));

    if (idx + 1 == word.size()) {
        allPaths.push_back(currentPath);
    } else {
        int rows = static_cast<int>(mat.size());
        int cols = static_cast<int>(mat[0].size());
        for (int d = 0; d < 8; ++d) {
            int nr = r + DR[d];
            int nc = c + DC[d];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && !visited[nr][nc]) {
                dfsSearch(mat, word, nr, nc, idx + 1, visited, currentPath, allPaths);
            }
        }
    }

    // Quay lui: tra lai trang thai chua tham
    currentPath.pop_back();
    visited[r][c] = false;
}

std::vector<Path> findAllWordOccurrences(const std::vector<std::vector<char> >& mat,
                                         const std::string& word) {
    std::vector<Path> allPaths;
    if (mat.empty() || mat[0].empty() || word.empty()) {
        return allPaths;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());
    std::vector<std::vector<bool> > visited(rows, std::vector<bool>(cols, false));
    Path currentPath;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            if (mat[r][c] == word[0]) {
                dfsSearch(mat, word, r, c, 0, visited, currentPath, allPaths);
            }
        }
    }

    return allPaths;
}

void printPaths(const std::vector<Path>& paths) {
    std::cout << "Total matches: " << paths.size() << "\n";
    for (size_t i = 0; i < paths.size(); ++i) {
        std::cout << "  Match " << (i + 1) << ": ";
        for (size_t j = 0; j < paths[i].size(); ++j) {
            std::cout << "(" << paths[i][j].first << "," << paths[i][j].second << ")";
            if (j + 1 < paths[i].size()) {
                std::cout << " -> ";
            }
        }
        std::cout << "\n";
    }
}

int main() {
    // Test 1: Co ban - ma tran ky tu lon voi tu "CODE"
    std::vector<std::vector<char> > mat1 = {
        {'D', 'E', 'M', 'X', 'B'},
        {'A', 'O', 'E', 'P', 'E'},
        {'D', 'D', 'C', 'O', 'D'},
        {'E', 'B', 'E', 'D', 'S'},
        {'C', 'P', 'Y', 'E', 'N'}
    };
    std::string word1 = "CODE";
    std::vector<Path> out1 = findAllWordOccurrences(mat1, word1);
    std::cout << "Test 1 (word = \"CODE\"):\n";
    printPaths(out1);
    std::cout << "Expected count: 8\n\n";
    assert(out1.size() == 8);

    // Test 2: Truong hop bien - chuoi rong, ma tran rong, chuoi 1 ky tu
    std::vector<std::vector<char> > mat2_empty;
    assert(findAllWordOccurrences(mat2_empty, "A").empty());
    assert(findAllWordOccurrences(mat1, "").empty());

    std::vector<std::vector<char> > mat2_single = {
        {'A', 'B'},
        {'C', 'A'}
    };
    std::vector<Path> out2 = findAllWordOccurrences(mat2_single, "A");
    std::vector<Path> expected2 = {
        {std::make_pair(0, 0)},
        {std::make_pair(1, 1)}
    };
    std::cout << "Test 2 (single char \"A\"):\n";
    printPaths(out2);
    std::cout << "Expected count: 2\n\n";
    assert(out2 == expected2);

    // Test 3: Truong hop dac biet - chuoi doi xung "ABA" kiem tra khong lap lai o cu
    std::vector<std::vector<char> > mat3 = {
        {'A', 'B'},
        {'A', 'C'}
    };
    std::vector<Path> out3 = findAllWordOccurrences(mat3, "ABA");
    // Cac duong hop le: (0,0)->(0,1)->(1,0) va (1,0)->(0,1)->(0,0)
    std::vector<Path> expected3 = {
        {std::make_pair(0, 0), std::make_pair(0, 1), std::make_pair(1, 0)},
        {std::make_pair(1, 0), std::make_pair(0, 1), std::make_pair(0, 0)}
    };
    std::cout << "Test 3 (word = \"ABA\", no cell revisit):\n";
    printPaths(out3);
    std::cout << "Expected count: 2\n\n";
    assert(out3 == expected3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

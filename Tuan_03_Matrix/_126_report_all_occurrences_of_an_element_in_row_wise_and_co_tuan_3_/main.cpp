#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

// Tim tat ca vi tri xuat hien cua key trong ma tran da sap xep theo hang va cot
// Do phuc tap O(M + N + K) voi K la so lan xuat hien (O(M + N) neu cac phan tu phan biet)
std::vector<std::pair<int, int> > findAllOccurrences(
    const std::vector<std::vector<int> >& mat, int key) {
    std::vector<std::pair<int, int> > result;
    if (mat.empty() || mat[0].empty()) {
        return result;
    }

    int rows = static_cast<int>(mat.size());
    int cols = static_cast<int>(mat[0].size());

    // Bat dau tu goc tren ben phai
    int r = 0;
    int c = cols - 1;

    while (r < rows && c >= 0) {
        if (mat[r][c] < key) {
            // Ca hang r tu cot 0..c deu < key
            ++r;
        } else if (mat[r][c] > key) {
            // Ca cot c tu hang r..rows-1 deu > key
            --c;
        } else {
            // Tim thay key tai (r, c): quet sang trai trong hang r de khong bo sot trung lap
            int left = c;
            while (left >= 0 && mat[r][left] == key) {
                --left;
            }
            // Ghi nhan theo thu tu tang dan cot
            for (int col = left + 1; col <= c; ++col) {
                result.push_back(std::make_pair(r, col));
            }
            // Chuyen xuong hang ke tiep, giu nguyen gioi han cot c
            ++r;
        }
    }

    return result;
}

void printOccurrences(const std::vector<std::pair<int, int> >& occ) {
    std::cout << "[";
    for (size_t i = 0; i < occ.size(); ++i) {
        std::cout << "(" << occ[i].first << ", " << occ[i].second << ")";
        if (i + 1 < occ.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Co ban - cac phan tu phan biet, xuat hien nhieu lan tren cac hang/cot khac nhau
    std::vector<std::vector<int> > mat1 = {
        {-4, -3, -1,  3,  5},
        {-3, -2,  2,  4,  6},
        {-1,  1,  3,  5,  8},
        {-1,  2,  4,  7,  9}
    };
    int key1 = 3;
    std::vector<std::pair<int, int> > expected1 = {
        std::make_pair(0, 3),
        std::make_pair(2, 2)
    };
    std::vector<std::pair<int, int> > out1 = findAllOccurrences(mat1, key1);
    std::cout << "Test 1 (key = 3):\nOutput:   ";
    printOccurrences(out1);
    std::cout << "\nExpected: ";
    printOccurrences(expected1);
    std::cout << "\n\n";
    assert(out1 == expected1);

    // Test 2: Truong hop bien - khong tim thay va ma tran rong / 1x1
    std::vector<std::vector<int> > mat2_empty;
    assert(findAllOccurrences(mat2_empty, 5).empty());

    std::vector<std::vector<int> > mat2_single = {{7}};
    std::vector<std::pair<int, int> > out2_hit = findAllOccurrences(mat2_single, 7);
    std::vector<std::pair<int, int> > out2_miss = findAllOccurrences(mat2_single, 10);
    std::vector<std::pair<int, int> > expected2 = {std::make_pair(0, 0)};
    std::cout << "Test 2 (1x1 hit & miss):\nOutput hit: ";
    printOccurrences(out2_hit);
    std::cout << ", Output miss: ";
    printOccurrences(out2_miss);
    std::cout << "\n\n";
    assert(out2_hit == expected2);
    assert(out2_miss.empty());

    // Test 3: Truong hop dac biet - nhieu gia tri trung lap lien tiep theo ca hang va cot
    std::vector<std::vector<int> > mat3 = {
        {1, 2, 2},
        {2, 2, 3},
        {2, 3, 4}
    };
    int key3 = 2;
    std::vector<std::pair<int, int> > expected3 = {
        std::make_pair(0, 1),
        std::make_pair(0, 2),
        std::make_pair(1, 0),
        std::make_pair(1, 1),
        std::make_pair(2, 0)
    };
    std::vector<std::pair<int, int> > out3 = findAllOccurrences(mat3, key3);
    std::cout << "Test 3 (Duplicates, key = 2):\nOutput:   ";
    printOccurrences(out3);
    std::cout << "\nExpected: ";
    printOccurrences(expected3);
    std::cout << "\n\n";
    assert(out3 == expected3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

// Tim tat ca cac phan tu chung xuat hien trong moi hang cua ma tran M x N
std::vector<int> findCommonElements(const std::vector<std::vector<int>>& mat) {
    std::vector<int> result;
    if (mat.empty()) {
        return result;
    }

    int rows = (int)mat.size();
    for (int i = 0; i < rows; ++i) {
        if (mat[i].empty()) {
            return result;
        }
    }

    // mp[x] luu chi so hang (1-based) xa nhat ma x xuat hien lien tuc tu hang 0
    std::unordered_map<int, int> mp;

    // Khoi tao bang cac phan tu o hang dau tien (hang 0 -> gia tri 1)
    for (size_t j = 0; j < mat[0].size(); ++j) {
        mp[mat[0][j]] = 1;
    }

    // Duyet qua cac hang tiep theo tu hang 1 den rows - 1
    for (int i = 1; i < rows; ++i) {
        for (size_t j = 0; j < mat[i].size(); ++j) {
            int val = mat[i][j];
            // Chi cap nhat neu val da xuat hien o tat ca cac hang truoc do (0..i-1)
            // Dieu nay tu dong tranh dem trung lap nhieu lan trong cung mot hang
            std::unordered_map<int, int>::iterator it = mp.find(val);
            if (it != mp.end() && it->second == i) {
                it->second = i + 1;
            }
        }
    }

    // Thu thap cac phan tu co mat o tat ca cac hang (gia tri bang rows)
    for (std::unordered_map<int, int>::const_iterator it = mp.begin(); it != mp.end(); ++it) {
        if (it->second == rows) {
            result.push_back(it->first);
        }
    }

    // Sap xep ket qua tang dan de dam bao tinh xac dinh khi kiem thu
    std::sort(result.begin(), result.end());
    return result;
}

void printMatrix(const std::vector<std::vector<int>>& mat) {
    std::cout << "[";
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "[";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? ", " : "");
        }
        std::cout << "]" << (i + 1 < mat.size() ? ", " : "");
    }
    std::cout << "]";
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran co ban voi cac phan tu trung lap trong cung mot hang
    {
        std::vector<std::vector<int>> mat = {
            {1, 2, 1, 4, 8},
            {3, 7, 8, 5, 1},
            {8, 7, 7, 3, 1},
            {8, 1, 2, 7, 9}
        };
        std::vector<int> expected = {1, 8};
        std::vector<int> output = findCommonElements(mat);

        std::cout << "Test 1\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Ma tran chi co 1 hang chua so am va trung lap
    {
        std::vector<std::vector<int>> mat = {
            {-5, 0, -5, 3, 0}
        };
        std::vector<int> expected = {-5, 0, 3};
        std::vector<int> output = findCommonElements(mat);

        std::cout << "Test 2\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Ma tran khong co phan tu chung nao
    {
        std::vector<std::vector<int>> mat = {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 9}
        };
        std::vector<int> expected;
        std::vector<int> output = findCommonElements(mat);

        std::cout << "Test 3\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 4: Truong hop bien - ma tran rong
    {
        std::vector<std::vector<int>> mat;
        std::vector<int> expected;
        std::vector<int> output = findCommonElements(mat);

        std::cout << "Test 4\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

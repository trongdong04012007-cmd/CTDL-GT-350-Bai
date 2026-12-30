#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

struct HeapNode {
    int value;
    size_t row;
    size_t col;

    HeapNode(int v, size_t r, size_t c) : value(v), row(r), col(c) {}
};

struct CompareNode {
    bool operator()(const HeapNode& a, const HeapNode& b) const {
        return a.value > b.value;
    }
};

// Tron M danh sach da sap xep, moi danh sach gom N phan tu bang Min-Heap
std::vector<int> mergeEqualLengthLists(const std::vector<std::vector<int> >& matrix) {
    if (matrix.empty()) {
        return std::vector<int>();
    }

    std::priority_queue<HeapNode, std::vector<HeapNode>, CompareNode> minHeap;
    size_t totalElements = 0;

    // Day phan tu dau tien cua moi hang vao Min-Heap
    for (size_t r = 0; r < matrix.size(); ++r) {
        totalElements += matrix[r].size();
        if (!matrix[r].empty()) {
            minHeap.push(HeapNode(matrix[r][0], r, 0));
        }
    }

    std::vector<int> result;
    result.reserve(totalElements);

    // Rut phan tu nho nhat va day phan tu ke tiep tren cung hang vao Min-Heap
    while (!minHeap.empty()) {
        HeapNode top = minHeap.top();
        minHeap.pop();
        result.push_back(top.value);

        size_t nextCol = top.col + 1;
        if (nextCol < matrix[top.row].size()) {
            minHeap.push(HeapNode(matrix[top.row][nextCol], top.row, nextCol));
        }
    }

    return result;
}

static void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

static void printMatrix(const std::vector<std::vector<int> >& mat) {
    std::cout << "[";
    for (size_t i = 0; i < mat.size(); ++i) {
        if (i > 0) std::cout << ", ";
        printVector(mat[i]);
    }
    std::cout << "]";
}

int main() {
    // Test 1: Ma tran 4x4 kinh dien
    {
        std::vector<std::vector<int> > matrix;
        matrix.push_back(std::vector<int>{10, 20, 30, 40});
        matrix.push_back(std::vector<int>{15, 25, 35, 45});
        matrix.push_back(std::vector<int>{27, 29, 37, 48});
        matrix.push_back(std::vector<int>{32, 33, 39, 50});

        std::vector<int> expected{10, 15, 20, 25, 27, 29, 30, 32, 33, 35, 37, 39, 40, 45, 48, 50};
        std::vector<int> output = mergeEqualLengthLists(matrix);

        std::cout << "Test 1\nInput: ";
        printMatrix(matrix);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Ma tran 3x3 chua so am va gia tri trung lap
    {
        std::vector<std::vector<int> > matrix;
        matrix.push_back(std::vector<int>{-10, 0, 5});
        matrix.push_back(std::vector<int>{-4, 0, 8});
        matrix.push_back(std::vector<int>{-10, 2, 5});

        std::vector<int> expected{-10, -10, -4, 0, 0, 2, 5, 5, 8};
        std::vector<int> output = mergeEqualLengthLists(matrix);

        std::cout << "Test 2\nInput: ";
        printMatrix(matrix);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien: 4 danh sach moi danh sach 1 phan tu, 1 danh sach, va rong
    {
        std::vector<std::vector<int> > matrix;
        matrix.push_back(std::vector<int>{7});
        matrix.push_back(std::vector<int>{-2});
        matrix.push_back(std::vector<int>{4});
        matrix.push_back(std::vector<int>{1});

        std::vector<int> expected{-2, 1, 4, 7};
        std::vector<int> output = mergeEqualLengthLists(matrix);

        std::cout << "Test 3\nInput: ";
        printMatrix(matrix);
        std::cout << "\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);

        std::vector<std::vector<int> > emptyMat;
        assert(mergeEqualLengthLists(emptyMat).empty());

        std::vector<std::vector<int> > singleRow;
        singleRow.push_back(std::vector<int>{1, 3, 5});
        std::vector<int> expectedSingle{1, 3, 5};
        assert(mergeEqualLengthLists(singleRow) == expectedSingle);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

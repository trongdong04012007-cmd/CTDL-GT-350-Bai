#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

const int INF = 1000000000;

struct TSPResult {
    int minCost;
    std::vector<int> path;
};

struct Node {
    std::vector<std::vector<int>> reducedMatrix;
    std::vector<int> path;
    int cost;
    int vertex;
    int level;
};

struct CompareNode {
    bool operator()(const Node& a, const Node& b) const {
        return a.cost > b.cost;
    }
};

// Rut gon ma tran theo hang va cot, tra ve tong chi phi rut gon (can duoi tang them)
int reduceMatrix(std::vector<std::vector<int>>& mat, int n) {
    int reductionCost = 0;

    // Rut gon theo hang
    for (int i = 0; i < n; ++i) {
        int rowMin = INF;
        for (int j = 0; j < n; ++j) {
            if (mat[i][j] < rowMin) {
                rowMin = mat[i][j];
            }
        }
        if (rowMin != INF && rowMin > 0) {
            reductionCost += rowMin;
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] != INF) {
                    mat[i][j] -= rowMin;
                }
            }
        }
    }

    // Rut gon theo cot
    for (int j = 0; j < n; ++j) {
        int colMin = INF;
        for (int i = 0; i < n; ++i) {
            if (mat[i][j] < colMin) {
                colMin = mat[i][j];
            }
        }
        if (colMin != INF && colMin > 0) {
            reductionCost += colMin;
            for (int i = 0; i < n; ++i) {
                if (mat[i][j] != INF) {
                    mat[i][j] -= colMin;
                }
            }
        }
    }

    return reductionCost;
}

// Giai bai toan Nguoi du lich (TSP) bang Nhanh can (Branch and Bound - Reduced Cost Matrix)
TSPResult solveTSP(const std::vector<std::vector<int>>& costMatrix) {
    int n = (int)costMatrix.size();
    if (n == 0) {
        return {0, std::vector<int>()};
    }
    if (n == 1) {
        return {0, std::vector<int>{0, 0}};
    }

    std::priority_queue<Node, std::vector<Node>, CompareNode> pq;

    // Khoi tao nut goc tai thanh pho 0
    Node root;
    root.reducedMatrix = costMatrix;
    for (int i = 0; i < n; ++i) {
        root.reducedMatrix[i][i] = INF;
    }
    root.path.push_back(0);
    root.vertex = 0;
    root.level = 0;
    root.cost = reduceMatrix(root.reducedMatrix, n);

    if (root.cost >= INF) {
        return {-1, std::vector<int>()};
    }

    pq.push(root);

    int bestCost = INF;
    std::vector<int> bestPath;

    while (!pq.empty()) {
        Node minNode = pq.top();
        pq.pop();

        // Cat nhanh: can duoi cua nut nho nhat da >= ket qua tot nhat hien tai
        if (minNode.cost >= bestCost) {
            break;
        }

        int i = minNode.vertex;

        // Neu da di qua tat ca n thanh pho (level == n - 1), quay ve thanh pho 0
        if (minNode.level == n - 1) {
            if (costMatrix[i][0] < INF) {
                std::vector<int> tour = minNode.path;
                tour.push_back(0);
                // Tinh lai tong chi phi thuc te de xac minh tuyet doi
                int actualCost = 0;
                for (int k = 0; k < n; ++k) {
                    actualCost += costMatrix[tour[k]][tour[k + 1]];
                }
                if (actualCost < bestCost) {
                    bestCost = actualCost;
                    bestPath = tour;
                }
            }
            continue;
        }

        // Mo rong cac thanh pho ke tiep j chua di qua
        for (int j = 0; j < n; ++j) {
            if (minNode.reducedMatrix[i][j] >= INF) {
                continue;
            }
            // Neu j la thanh pho cuoi cung, kiem tra xem co duong quay ve 0 hay khong
            if (minNode.level + 1 == n - 1 && costMatrix[j][0] >= INF) {
                continue;
            }

            Node child;
            child.reducedMatrix = minNode.reducedMatrix;
            int edgeReducedCost = child.reducedMatrix[i][j];

            // Vo hieu hoa hang i va cot j de tranh chon lai dinh nguon/dich
            for (int k = 0; k < n; ++k) {
                child.reducedMatrix[i][k] = INF;
                child.reducedMatrix[k][j] = INF;
            }
            // Ngan chu trinh con quay som ve 0
            child.reducedMatrix[j][0] = INF;

            child.path = minNode.path;
            child.path.push_back(j);
            child.vertex = j;
            child.level = minNode.level + 1;
            child.cost = minNode.cost + edgeReducedCost + reduceMatrix(child.reducedMatrix, n);

            if (child.cost < bestCost) {
                pq.push(child);
            }
        }
    }

    if (bestCost >= INF) {
        return {-1, std::vector<int>()};
    }
    return {bestCost, bestPath};
}

void printMatrix(const std::vector<std::vector<int>>& mat) {
    std::cout << "[";
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "[";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            if (mat[i][j] >= INF) {
                std::cout << "INF";
            } else {
                std::cout << mat[i][j];
            }
            std::cout << (j + 1 < mat[i].size() ? ", " : "");
        }
        std::cout << "]" << (i + 1 < mat.size() ? ", " : "");
    }
    std::cout << "]";
}

void printPath(const std::vector<int>& path) {
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
    }
}

int main() {
    // Test 1: Ma tran 4 thanh pho doi xung co ban
    {
        std::vector<std::vector<int>> mat = {
            {INF, 10, 15, 20},
            {10, INF, 35, 25},
            {15, 35, INF, 30},
            {20, 25, 30, INF}
        };
        TSPResult res = solveTSP(mat);
        int expectedCost = 80;

        std::cout << "Test 1\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: cost = " << res.minCost << ", path = ";
        printPath(res.path);
        std::cout << "\nExpected: cost = " << expectedCost << "\n\n";
        assert(res.minCost == expectedCost);
        assert((int)res.path.size() == 5 && res.path.front() == 0 && res.path.back() == 0);
    }

    // Test 2: Ma tran 5 thanh pho
    {
        std::vector<std::vector<int>> mat = {
            {INF, 10, 8, 9, 7},
            {10, INF, 10, 5, 6},
            {8, 10, INF, 8, 9},
            {9, 5, 8, INF, 6},
            {7, 6, 9, 6, INF}
        };
        TSPResult res = solveTSP(mat);
        int expectedCost = 34;

        std::cout << "Test 2\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: cost = " << res.minCost << ", path = ";
        printPath(res.path);
        std::cout << "\nExpected: cost = " << expectedCost << "\n\n";
        assert(res.minCost == expectedCost);
        assert((int)res.path.size() == 6 && res.path.front() == 0 && res.path.back() == 0);
    }

    // Test 3: Ma tran 4 thanh pho bat doi xung co lo trinh toi uu duy nhat
    {
        std::vector<std::vector<int>> mat = {
            {INF, 2, 9, 10},
            {1, INF, 6, 4},
            {15, 7, INF, 8},
            {6, 3, 12, INF}
        };
        TSPResult res = solveTSP(mat);
        int expectedCost = 21;
        std::vector<int> expectedPath = {0, 2, 3, 1, 0};

        std::cout << "Test 3\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: cost = " << res.minCost << ", path = ";
        printPath(res.path);
        std::cout << "\nExpected: cost = " << expectedCost << ", path = 0 -> 2 -> 3 -> 1 -> 0\n\n";
        assert(res.minCost == expectedCost);
        assert(res.path == expectedPath);
    }

    // Test 4: Do thi khong co chu trinh Hamilton (khong co duong ve 0)
    {
        std::vector<std::vector<int>> mat = {
            {INF, 5, INF},
            {INF, INF, 5},
            {INF, 5, INF}
        };
        TSPResult res = solveTSP(mat);
        int expectedCost = -1;

        std::cout << "Test 4\nInput: ";
        printMatrix(mat);
        std::cout << "\nOutput: cost = " << res.minCost << "\n";
        std::cout << "Expected: cost = " << expectedCost << " (no tour)\n\n";
        assert(res.minCost == expectedCost);
        assert(res.path.empty());
    }

    std::cout << "All tests passed!\n";
    return 0;
}

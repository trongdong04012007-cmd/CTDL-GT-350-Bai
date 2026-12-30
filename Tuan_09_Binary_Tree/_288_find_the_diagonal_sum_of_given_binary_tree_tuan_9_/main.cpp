#include <cassert>
#include <iostream>
#include <vector>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// DFS tinh tong theo tung duong cheo:
// Di sang con phai giu nguyen chi so duong cheo (d), di sang con trai tang chi so (d + 1)
void diagonalSumHelper(Node* root, int diag, std::vector<long long>& sums) {
    if (root == nullptr) {
        return;
    }
    if (diag >= (int)sums.size()) {
        sums.resize((size_t)(diag + 1), 0LL);
    }
    sums[(size_t)diag] += root->data;

    diagonalSumHelper(root->left, diag + 1, sums);
    diagonalSumHelper(root->right, diag, sums);
}

std::vector<long long> findDiagonalSum(Node* root) {
    std::vector<long long> sums;
    diagonalSumHelper(root, 0, sums);
    return sums;
}

void printVector(const std::vector<long long>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan chuan gom 3 duong cheo
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->right->left = new Node(5);
        root->right->right = new Node(6);
        root->right->left->left = new Node(7);
        root->right->left->right = new Node(8);

        std::vector<long long> out = findDiagonalSum(root);
        std::vector<long long> expected = {10, 15, 11};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [1, 2, 3, 4, null, 5, 6, null, null, 7, 8]\n";
        std::cout << "Output: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        std::vector<long long> outEmpty = findDiagonalSum(nullptr);
        std::vector<long long> expectedEmpty;

        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\n";
        std::cout << "Output: ";
        printVector(outEmpty);
        std::cout << "\nExpected: ";
        printVector(expectedEmpty);
        std::cout << "\n\n";
        assert(outEmpty == expectedEmpty);

        Node* single = new Node(25);
        std::vector<long long> outSingle = findDiagonalSum(single);
        std::vector<long long> expectedSingle = {25};

        std::cout << "Test 2b (Single node)\n";
        std::cout << "Input: [25]\n";
        std::cout << "Output: ";
        printVector(outSingle);
        std::cout << "\nExpected: ";
        printVector(expectedSingle);
        std::cout << "\n\n";
        assert(outSingle == expectedSingle);
        freeTree(single);
    }

    // Test 3: Cay chua gia tri am va lech khong deu
    {
        Node* root = new Node(10);
        root->left = new Node(-5);
        root->right = new Node(-2);
        root->left->left = new Node(-3);
        root->left->right = new Node(4);
        root->right->right = new Node(7);

        std::vector<long long> out = findDiagonalSum(root);
        // Cheo 0: 10 + (-2) + 7 = 15
        // Cheo 1: (-5) + 4 = -1
        // Cheo 2: -3
        std::vector<long long> expected = {15, -1, -3};

        std::cout << "Test 3\n";
        std::cout << "Input: Tree [10, -5, -2, -3, 4, null, 7]\n";
        std::cout << "Output: ";
        printVector(out);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

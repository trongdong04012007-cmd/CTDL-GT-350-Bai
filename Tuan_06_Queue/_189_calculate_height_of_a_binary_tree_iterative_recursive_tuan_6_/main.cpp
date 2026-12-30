#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <string>

struct Node {
    int data;
    Node* left;
    Node* right;

    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Cach 1: Tinh chieu cao cay nhi phan bang de quy (DFS)
// Quy uoc: cay rong co chieu cao = 0, cay 1 nut co chieu cao = 1
int heightRecursive(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    int leftHeight = heightRecursive(root->left);
    int rightHeight = heightRecursive(root->right);
    return 1 + std::max(leftHeight, rightHeight);
}

// Cach 2: Tinh chieu cao cay nhi phan bang vong lap su dung Queue (BFS theo tang)
int heightIterative(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    std::queue<const Node*> q;
    q.push(root);
    int height = 0;

    while (!q.empty()) {
        // So luong nut o tang hien tai
        std::size_t levelSize = q.size();
        for (std::size_t i = 0; i < levelSize; ++i) {
            const Node* curr = q.front();
            q.pop();

            if (curr->left != nullptr) {
                q.push(curr->left);
            }
            if (curr->right != nullptr) {
                q.push(curr->right);
            }
        }
        // Tang chieu cao sau khi duyet xong moi tang
        ++height;
    }

    return height;
}

void runTest(int testId, const std::string& desc, const Node* root, int expected) {
    int hRec = heightRecursive(root);
    int hIter = heightIterative(root);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: " << desc << "\n";
    std::cout << "Output: recursive=" << hRec << ", iterative=" << hIter << "\n";
    std::cout << "Expected: " << expected << "\n\n";
    assert(hRec == expected);
    assert(hIter == expected);
}

int main() {
    // Test 1: Cay can bang 3 tang
    //        15
    //       /  \
    //     10    20
    //    /  \  /  \
    //   8  12 16  25
    Node* tree1 = new Node(15);
    tree1->left = new Node(10);
    tree1->right = new Node(20);
    tree1->left->left = new Node(8);
    tree1->left->right = new Node(12);
    tree1->right->left = new Node(16);
    tree1->right->right = new Node(25);
    runTest(1, "Balanced binary tree with 7 nodes (3 levels)", tree1, 3);
    freeTree(tree1);

    // Test 2: Cay rong (chieu cao = 0)
    Node* tree2 = nullptr;
    runTest(2, "Empty tree (nullptr)", tree2, 0);

    // Test 3: Cay chi co 1 nut goc (chieu cao = 1)
    Node* tree3 = new Node(42);
    runTest(3, "Single node tree (root=42)", tree3, 1);
    freeTree(tree3);

    // Test 4: Cay lech trai 4 tang (1 -> 2 -> 3 -> 4)
    Node* tree4 = new Node(1);
    tree4->left = new Node(2);
    tree4->left->left = new Node(3);
    tree4->left->left->left = new Node(4);
    runTest(4, "Left-skewed tree with 4 nodes", tree4, 4);
    freeTree(tree4);

    std::cout << "All tests passed!\n";
    return 0;
}

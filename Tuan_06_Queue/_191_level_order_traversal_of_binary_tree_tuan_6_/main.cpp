#include <cassert>
#include <cstddef>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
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

// Duyet cay nhi phan theo muc (Level Order Traversal / BFS) bang Queue
std::vector<int> levelOrderTraversal(const Node* root) {
    std::vector<int> result;
    if (root == nullptr) {
        return result;
    }

    std::queue<const Node*> q;
    q.push(root);

    while (!q.empty()) {
        const Node* curr = q.front();
        q.pop();

        result.push_back(curr->data);

        // Dua con trai truoc, con phai sau de duyet tu trai sang phai o moi muc
        if (curr->left != nullptr) {
            q.push(curr->left);
        }
        if (curr->right != nullptr) {
            q.push(curr->right);
        }
    }

    return result;
}

std::string vectorToString(const std::vector<int>& vec) {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < vec.size(); ++i) {
        oss << vec[i];
        if (i + 1 < vec.size()) {
            oss << ", ";
        }
    }
    oss << "]";
    return oss.str();
}

void runTest(int testId, const std::string& desc, const Node* root, const std::vector<int>& expected) {
    std::vector<int> result = levelOrderTraversal(root);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: " << desc << "\n";
    std::cout << "Output: " << vectorToString(result) << "\n";
    std::cout << "Expected: " << vectorToString(expected) << "\n\n";
    assert(result == expected);
}

int main() {
    // Test 1: Cay nhi phan day du 7 nut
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
    runTest(1, "Complete binary tree with 7 nodes", tree1, {15, 10, 20, 8, 12, 16, 25});
    freeTree(tree1);

    // Test 2: Cay khong day du (thieu mot so nut con)
    //        1
    //       / \
    //      2   3
    //       \   \
    //        4   5
    Node* tree2 = new Node(1);
    tree2->left = new Node(2);
    tree2->right = new Node(3);
    tree2->left->right = new Node(4);
    tree2->right->right = new Node(5);
    runTest(2, "Incomplete binary tree", tree2, {1, 2, 3, 4, 5});
    freeTree(tree2);

    // Test 3: Truong hop bien - cay rong va cay 1 nut
    Node* tree3 = nullptr;
    runTest(3, "Empty tree (nullptr)", tree3, {});

    Node* tree4 = new Node(-7);
    runTest(4, "Single node tree (root=-7)", tree4, {-7});
    freeTree(tree4);

    std::cout << "All tests passed!\n";
    return 0;
}

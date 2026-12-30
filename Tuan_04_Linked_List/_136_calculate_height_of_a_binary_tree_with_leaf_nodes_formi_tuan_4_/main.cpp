#include <algorithm>
#include <cassert>
#include <iostream>
#include <unordered_set>
#include <vector>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Kiem tra nut la trong cay co danh sach lien ket doi vong o cac nut la
// Mot nut la node thoa man: node->left->right == node va node->right->left == node
bool isLeaf(const Node* node) {
    if (node == nullptr) {
        return false;
    }
    return (node->left != nullptr && node->left->right == node) &&
           (node->right != nullptr && node->right->left == node);
}

// Tinh chieu cao cua cay nhi phan (tinh theo so nut tren duong di dai nhat tu goc den la)
// Cay rong co chieu cao 0, cay chi co 1 nut goc (la nut la) co chieu cao 1
int maxHeight(const Node* root) {
    if (root == nullptr) {
        return 0;
    }
    if (isLeaf(root)) {
        return 1;
    }
    int leftH = maxHeight(root->left);
    int rightH = maxHeight(root->right);
    return 1 + std::max(leftH, rightH);
}

// Giai phong bo nho cay mot cach an toan, tranh lap vo han tren con tro la
void freeTree(Node* root, std::unordered_set<Node*>& visited) {
    if (root == nullptr || visited.count(root) > 0) {
        return;
    }
    visited.insert(root);
    if (!isLeaf(root)) {
        freeTree(root->left, visited);
        freeTree(root->right, visited);
    }
    delete root;
}

void freeTree(Node* root) {
    std::unordered_set<Node*> visited;
    freeTree(root, visited);
}

// Noi danh sach cac nut la thanh danh sach lien ket doi vong
void linkLeavesCircularly(const std::vector<Node*>& leaves) {
    size_t n = leaves.size();
    if (n == 0) {
        return;
    }
    for (size_t i = 0; i < n; ++i) {
        Node* prevLeaf = leaves[(i + n - 1) % n];
        Node* nextLeaf = leaves[(i + 1) % n];
        leaves[i]->left = prevLeaf;
        leaves[i]->right = nextLeaf;
    }
}

int main() {
    // Test 1: Cay nhi phan tong quat co chieu cao = 4
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    //  /
    // 6
    // Cac nut la: 6, 5, 3
    {
        Node* n1 = new Node(1);
        Node* n2 = new Node(2);
        Node* n3 = new Node(3);
        Node* n4 = new Node(4);
        Node* n5 = new Node(5);
        Node* n6 = new Node(6);

        n1->left = n2;
        n1->right = n3;
        n2->left = n4;
        n2->right = n5;
        n4->left = n6;

        std::vector<Node*> leaves;
        leaves.push_back(n6);
        leaves.push_back(n5);
        leaves.push_back(n3);
        linkLeavesCircularly(leaves);

        int output = maxHeight(n1);
        int expected = 4;
        std::cout << "Test 1 | Input: Tree(1->2,3; 2->4,5; 4->6; leaves 6<->5<->3) | Output: "
                  << output << " | Expected: " << expected << "\n";
        assert(output == expected);
        freeTree(n1);
    }

    // Test 2: Cay chi co 1 nut goc (cung la nut la duy nhat)
    {
        Node* root = new Node(10);
        std::vector<Node*> leaves;
        leaves.push_back(root);
        linkLeavesCircularly(leaves);

        int output = maxHeight(root);
        int expected = 1;
        std::cout << "Test 2 | Input: Single leaf node (10->left=10, 10->right=10) | Output: "
                  << output << " | Expected: " << expected << "\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Cay rong
    {
        Node* root = nullptr;
        int output = maxHeight(root);
        int expected = 0;
        std::cout << "Test 3 | Input: Empty tree (nullptr) | Output: "
                  << output << " | Expected: " << expected << "\n";
        assert(output == expected);
    }

    // Test 4: Cay lech (skewed tree) co 3 nut, 1 la duy nhat
    {
        Node* n1 = new Node(1);
        Node* n2 = new Node(2);
        Node* n3 = new Node(3);
        n1->left = n2;
        n2->right = n3;

        std::vector<Node*> leaves;
        leaves.push_back(n3);
        linkLeavesCircularly(leaves);

        int output = maxHeight(n1);
        int expected = 3;
        std::cout << "Test 4 | Input: Skewed tree (1->left=2, 2->right=3, leaf 3) | Output: "
                  << output << " | Expected: " << expected << "\n";
        assert(output == expected);
        freeTree(n1);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

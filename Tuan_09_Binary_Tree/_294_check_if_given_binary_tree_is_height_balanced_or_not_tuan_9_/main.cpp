#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>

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

// Kiem tra can bang chieu cao theo kieu bottom-up O(N):
// Tra ve -1 neu cay con mat can bang, nguoc lai tra ve chieu cao thuc te
int checkHeight(Node* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = checkHeight(root->left);
    if (leftHeight == -1) {
        return -1;
    }

    int rightHeight = checkHeight(root->right);
    if (rightHeight == -1) {
        return -1;
    }

    if (std::abs(leftHeight - rightHeight) > 1) {
        return -1;
    }

    return 1 + std::max(leftHeight, rightHeight);
}

bool isHeightBalanced(Node* root) {
    return checkHeight(root) != -1;
}

int main() {
    // Test 1: Cay can bang chieu cao
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->right = new Node(6);

        bool out = isHeightBalanced(root);
        std::cout << "Test 1\n";
        std::cout << "Input: Tree [1, 2, 3, 4, 5, null, 6]\n";
        std::cout << "Output: " << (out ? "true" : "false") << "\n";
        std::cout << "Expected: true\n\n";

        assert(out == true);
        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut (mac dinh can bang)
    {
        bool outEmpty = isHeightBalanced(nullptr);
        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\n";
        std::cout << "Output: " << (outEmpty ? "true" : "false") << "\n";
        std::cout << "Expected: true\n\n";
        assert(outEmpty == true);

        Node* single = new Node(100);
        bool outSingle = isHeightBalanced(single);
        std::cout << "Test 2b (Single node)\n";
        std::cout << "Input: [100]\n";
        std::cout << "Output: " << (outSingle ? "true" : "false") << "\n";
        std::cout << "Expected: true\n\n";
        assert(outSingle == true);
        freeTree(single);
    }

    // Test 3: Cay lech tai nut goc
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->left->left = new Node(5);

        bool out = isHeightBalanced(root);
        std::cout << "Test 3\n";
        std::cout << "Input: Tree [1, 2, 3, 4, null, null, null, 5]\n";
        std::cout << "Output: " << (out ? "true" : "false") << "\n";
        std::cout << "Expected: false\n\n";

        assert(out == false);
        freeTree(root);
    }

    // Test 4: Chieu cao trai va phai o goc bang nhau nhung cay con ben trong bi mat can bang
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->left->left = new Node(6);
        root->right->right = new Node(5);
        root->right->right->right = new Node(7);

        bool out = isHeightBalanced(root);
        std::cout << "Test 4\n";
        std::cout << "Input: Root has equal left/right height (3), but subtrees 2 and 3 are unbalanced\n";
        std::cout << "Output: " << (out ? "true" : "false") << "\n";
        std::cout << "Expected: false\n\n";

        assert(out == false);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

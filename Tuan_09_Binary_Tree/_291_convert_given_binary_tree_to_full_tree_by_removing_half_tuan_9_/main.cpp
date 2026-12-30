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

// Loai bo cac nut ban phan (half nodes - chi co dung 1 con) theo thu tu hau tu (Postorder)
Node* removeHalfNodes(Node* root) {
    if (root == nullptr) {
        return nullptr;
    }

    // Xu ly hai cay con truoc
    root->left = removeHalfNodes(root->left);
    root->right = removeHalfNodes(root->right);

    // Neu la nut la (0 con): giu nguyen
    if (root->left == nullptr && root->right == nullptr) {
        return root;
    }

    // Neu chi co con phai: xoa nut hien tai va tra ve con phai
    if (root->left == nullptr) {
        Node* newRoot = root->right;
        delete root;
        return newRoot;
    }

    // Neu chi co con trai: xoa nut hien tai va tra ve con trai
    if (root->right == nullptr) {
        Node* newRoot = root->left;
        delete root;
        return newRoot;
    }

    // Co du 2 con: giu nguyen
    return root;
}

bool isFullBinaryTree(Node* root) {
    if (root == nullptr) {
        return true;
    }
    if (root->left == nullptr && root->right == nullptr) {
        return true;
    }
    if (root->left != nullptr && root->right != nullptr) {
        return isFullBinaryTree(root->left) && isFullBinaryTree(root->right);
    }
    return false;
}

void inorder(Node* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left, out);
    out.push_back(root->data);
    inorder(root->right, out);
}

void printVector(const std::vector<int>& v) {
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
    // Test 1: Cay chua nhieu nut ban phan o ca hai nhanh
    {
        Node* root = new Node(0);
        root->left = new Node(1);
        root->right = new Node(2);
        root->left->left = new Node(3);
        root->left->left->left = new Node(5);
        root->right->right = new Node(4);
        root->right->right->left = new Node(6);
        root->right->right->right = new Node(7);

        root = removeHalfNodes(root);

        std::vector<int> out;
        inorder(root, out);
        std::vector<int> expected = {5, 0, 6, 4, 7};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [0, 1, 2, 3, null, null, 4, 5, null, 6, 7]\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(isFullBinaryTree(root));
        assert(out == expected);
        freeTree(root);
    }

    // Test 2: Cay rong va cay chi co 1 nut
    {
        Node* emptyRoot = removeHalfNodes(nullptr);
        assert(emptyRoot == nullptr);
        assert(isFullBinaryTree(emptyRoot));
        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\nOutput: []\nExpected: []\n\n";

        Node* single = new Node(10);
        single = removeHalfNodes(single);
        std::vector<int> out;
        inorder(single, out);
        std::vector<int> expected = {10};

        std::cout << "Test 2b (Single node)\n";
        std::cout << "Input: [10]\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(isFullBinaryTree(single));
        assert(out == expected);
        freeTree(single);
    }

    // Test 3: Chuoi nut ban phan noi tiep nhau dan toi 1 nut la duy nhat
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->left->right = new Node(3);
        root->left->right->left = new Node(4);

        root = removeHalfNodes(root);

        std::vector<int> out;
        inorder(root, out);
        std::vector<int> expected = {4};

        std::cout << "Test 3\n";
        std::cout << "Input: Chain 1 -> L:2 -> R:3 -> L:4\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(isFullBinaryTree(root));
        assert(out == expected);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

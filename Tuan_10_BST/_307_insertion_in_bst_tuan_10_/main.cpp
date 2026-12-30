#include <iostream>
#include <vector>
#include <climits>
#include <cassert>

// Cau truc nut BST
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Chen mot khoa vao BST (bo qua neu khoa da ton tai)
Node* insertBST(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }
    if (key < root->data) {
        root->left = insertBST(root->left, key);
    } else if (key > root->data) {
        root->right = insertBST(root->right, key);
    }
    return root;
}

void inorder(const Node* root, std::vector<int>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->data);
    inorder(root->right, out);
}

bool isValidBST(const Node* root, long long minVal, long long maxVal) {
    if (!root) return true;
    long long v = static_cast<long long>(root->data);
    if (v <= minVal || v >= maxVal) return false;
    return isValidBST(root->left, minVal, v) && isValidBST(root->right, v, maxVal);
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& keys, const std::vector<int>& expectedInorder) {
    Node* root = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        root = insertBST(root, keys[i]);
    }

    std::vector<int> actualInorder;
    inorder(root, actualInorder);

    std::cout << "Test " << testId << ":\n";
    std::cout << "  Insert keys:      ";
    printVector(keys);
    std::cout << "\n  Output inorder:   ";
    printVector(actualInorder);
    std::cout << "\n  Expected inorder: ";
    printVector(expectedInorder);
    std::cout << "\n\n";

    assert(isValidBST(root, LLONG_MIN, LLONG_MAX));
    assert(actualInorder == expectedInorder);

    deleteTree(root);
}

int main() {
    // Test 1: Chen tap khoa tieu chuan
    int k1[] = {15, 10, 20, 8, 12, 16, 25};
    int e1[] = {8, 10, 12, 15, 16, 20, 25};
    runTest(1, std::vector<int>(k1, k1 + 7), std::vector<int>(e1, e1 + 7));

    // Test 2: Chen khoa trung lap va so am
    int k2[] = {0, -5, 10, -5, 0, 3, -10};
    int e2[] = {-10, -5, 0, 3, 10};
    runTest(2, std::vector<int>(k2, k2 + 7), std::vector<int>(e2, e2 + 5));

    // Test 3: Chen 1 phan tu
    int k3[] = {42};
    int e3[] = {42};
    runTest(3, std::vector<int>(k3, k3 + 1), std::vector<int>(e3, e3 + 1));

    // Test 4: Danh sach rong
    runTest(4, std::vector<int>(), std::vector<int>());

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

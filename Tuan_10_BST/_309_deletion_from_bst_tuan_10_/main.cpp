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

Node* insertBST(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->data) root->left = insertBST(root->left, key);
    else if (key > root->data) root->right = insertBST(root->right, key);
    return root;
}

// Tim nut co gia tri nho nhat trong cay con (inorder successor)
Node* findMinNode(Node* node) {
    Node* curr = node;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}

// Xoa mot khoa khoi BST va tra ve goc moi
Node* deleteFromBST(Node* root, int key) {
    if (root == nullptr) {
        return nullptr;
    }
    if (key < root->data) {
        root->left = deleteFromBST(root->left, key);
    } else if (key > root->data) {
        root->right = deleteFromBST(root->right, key);
    } else {
        // Truong hop 1 & 2: Nut co 0 hoac 1 con
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        // Truong hop 3: Nut co du 2 con -> thay bang inorder successor
        Node* succ = findMinNode(root->right);
        root->data = succ->data;
        root->right = deleteFromBST(root->right, succ->data);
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

void runTest(int testId, const char* desc, const std::vector<int>& initialKeys,
             int keyToDelete, const std::vector<int>& expectedInorder) {
    Node* root = nullptr;
    for (size_t i = 0; i < initialKeys.size(); ++i) {
        root = insertBST(root, initialKeys[i]);
    }

    root = deleteFromBST(root, keyToDelete);

    std::vector<int> actualInorder;
    inorder(root, actualInorder);

    std::cout << "Test " << testId << " (" << desc << "):\n";
    std::cout << "  Delete key:       " << keyToDelete << "\n";
    std::cout << "  Output inorder:   ";
    printVector(actualInorder);
    std::cout << "\n  Expected inorder: ";
    printVector(expectedInorder);
    std::cout << "\n\n";

    assert(isValidBST(root, LLONG_MIN, LLONG_MAX));
    assert(actualInorder == expectedInorder);
    deleteTree(root);
}

int main() {
    int base[] = {15, 10, 20, 8, 12, 16, 25};
    std::vector<int> init(base, base + 7);

    // Test 1: Xoa nut la (8)
    int e1[] = {10, 12, 15, 16, 20, 25};
    runTest(1, "Delete leaf node", init, 8, std::vector<int>(e1, e1 + 6));

    // Test 2: Xoa nut co 1 con (them 9 vao 8 -> xoa 8)
    std::vector<int> init2 = init;
    init2.push_back(9);
    int e2[] = {9, 10, 12, 15, 16, 20, 25};
    runTest(2, "Delete node with one child", init2, 8, std::vector<int>(e2, e2 + 7));

    // Test 3: Xoa nut co 2 con (nut goc 15)
    int e3[] = {8, 10, 12, 16, 20, 25};
    runTest(3, "Delete node with two children", init, 15, std::vector<int>(e3, e3 + 6));

    // Test 4: Xoa khoa khong ton tai & xoa tren cay rong
    int e4[] = {8, 10, 12, 15, 16, 20, 25};
    runTest(4, "Delete non-existent key", init, 99, std::vector<int>(e4, e4 + 7));
    runTest(5, "Delete from empty tree", std::vector<int>(), 10, std::vector<int>());

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

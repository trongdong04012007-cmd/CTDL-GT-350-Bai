#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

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

Node* buildBST(const std::vector<int>& keys) {
    Node* root = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        root = insertBST(root, keys[i]);
    }
    return root;
}

void freeBST(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

// Xoa tat ca cac nut co khoa nam ngoai doan [low, high] ma van giu tinh chat BST
// Do phuc tap: O(n) thoi gian, O(h) khong gian ngan xep de quy
Node* trimBST(Node* root, int low, int high) {
    if (root == nullptr) {
        return nullptr;
    }

    // Neu nut hien tai < low: toan bo cay con trai deu < low -> giai phong va giu cay con phai da cat tia
    if (root->data < low) {
        freeBST(root->left);
        Node* rightTrimmed = trimBST(root->right, low, high);
        delete root;
        return rightTrimmed;
    }

    // Neu nut hien tai > high: toan bo cay con phai deu > high -> giai phong va giu cay con trai da cat tia
    if (root->data > high) {
        freeBST(root->right);
        Node* leftTrimmed = trimBST(root->left, low, high);
        delete root;
        return leftTrimmed;
    }

    // Nut hien tai nam trong [low, high]: tiep tuc cat tia hai cay con
    root->left = trimBST(root->left, low, high);
    root->right = trimBST(root->right, low, high);
    return root;
}

void inorder(Node* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left, out);
    out.push_back(root->data);
    inorder(root->right, out);
}

void printVec(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void runTrimTest(const char* name, const std::vector<int>& keys,
                 int low, int high, const std::vector<int>& expected) {
    Node* root = buildBST(keys);
    root = trimBST(root, low, high);

    std::vector<int> out;
    inorder(root, out);

    std::cout << name << " - Range [" << low << ", " << high << "] | Output: ";
    printVec(out);
    std::cout << " | Expected: ";
    printVec(expected);
    std::cout << "\n";

    assert(out == expected);
    freeBST(root);
}

int main() {
    // Test 1: Cat tia mot phan BST chuan
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        std::vector<int> expected = {10, 12, 15, 16, 20};
        runTrimTest("Test 1", keys, 9, 22, expected);
    }

    // Test 2: Truong hop bien (cay rong, khoang loai bo tat ca, khoang bao trum tat ca)
    {
        runTrimTest("Test 2a (Empty)", std::vector<int>(), 5, 15, std::vector<int>());

        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        runTrimTest("Test 2b (Exclude all)", keys, 100, 200, std::vector<int>());
        runTrimTest("Test 2c (Include all)", keys, 0, 50,
                    std::vector<int>{8, 10, 12, 15, 16, 20, 25});
    }

    // Test 3: BST chua khoa am va khoa duong
    {
        std::vector<int> keys = {-10, -20, -5, -15, -1, 5};
        std::vector<int> expected = {-15, -10, -5, -1};
        runTrimTest("Test 3 (Negatives)", keys, -15, -1, expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

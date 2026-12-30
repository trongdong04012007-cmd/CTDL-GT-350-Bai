#include <iostream>
#include <vector>
#include <climits>
#include <cassert>

// Cau truc nut cay nhi phan
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay
void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Kiem tra BST bang cach gioi han khoang gia tri hop le (minVal < node->data < maxVal)
bool isBSTHelper(const Node* node, long long minVal, long long maxVal) {
    if (node == nullptr) {
        return true;
    }
    long long val = static_cast<long long>(node->data);
    if (val <= minVal || val >= maxVal) {
        return false;
    }
    return isBSTHelper(node->left, minVal, val) &&
           isBSTHelper(node->right, val, maxVal);
}

bool isBST(const Node* root) {
    return isBSTHelper(root, LLONG_MIN, LLONG_MAX);
}

void collectPreorder(const Node* root, std::vector<int>& out) {
    if (!root) return;
    out.push_back(root->data);
    collectPreorder(root->left, out);
    collectPreorder(root->right, out);
}

void runTest(int testId, const char* desc, Node* root, bool expected) {
    bool result = isBST(root);
    std::vector<int> pre;
    collectPreorder(root, pre);

    std::cout << "Test " << testId << " (" << desc << "):\n";
    std::cout << "  Input tree preorder: [";
    for (size_t i = 0; i < pre.size(); ++i) {
        std::cout << pre[i] << (i + 1 < pre.size() ? ", " : "");
    }
    std::cout << "]\n";
    std::cout << "  Output:   " << (result ? "true" : "false") << "\n";
    std::cout << "  Expected: " << (expected ? "true" : "false") << "\n\n";

    assert(result == expected);
    deleteTree(root);
}

int main() {
    // Test 1: BST hop le gom ca so am va duong
    Node* t1 = new Node(10);
    t1->left = new Node(-5);
    t1->right = new Node(20);
    t1->left->left = new Node(-10);
    t1->left->right = new Node(0);
    t1->right->left = new Node(15);
    t1->right->right = new Node(30);
    runTest(1, "Valid BST", t1, true);

    // Test 2: Vi pham rang buoc to tien (nut 5 nam trong nhanh phai cua 20)
    Node* t2 = new Node(20);
    t2->left = new Node(10);
    t2->right = new Node(30);
    t2->right->left = new Node(5);
    t2->right->right = new Node(40);
    runTest(2, "Invalid BST violating ancestor bound", t2, false);

    // Test 3: Cay rong
    runTest(3, "Empty tree", nullptr, true);

    // Test 4: Gia tri bien INT_MIN / INT_MAX va nut trung lap
    Node* t4 = new Node(INT_MAX);
    t4->left = new Node(INT_MIN);
    runTest(4, "Boundary INT_MIN and INT_MAX", t4, true);

    Node* t5 = new Node(10);
    t5->left = new Node(10);
    runTest(5, "Duplicate value violation", t5, false);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

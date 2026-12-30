#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <sstream>
#include <cassert>

// Cau truc nut cay nhi phan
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

// Thu thap cac gia tri theo thu tu giua (inorder)
void storeInorder(const Node* root, std::vector<int>& vals) {
    if (!root) return;
    storeInorder(root->left, vals);
    vals.push_back(root->data);
    storeInorder(root->right, vals);
}

// Gan lai cac gia tri da sap xep theo dung thu tu inorder de giu nguyen cau truc cay
void assignInorder(Node* root, const std::vector<int>& sortedVals, size_t& idx) {
    if (!root) return;
    assignInorder(root->left, sortedVals, idx);
    root->data = sortedVals[idx++];
    assignInorder(root->right, sortedVals, idx);
}

// Chuyen doi Binary Tree sang BST giu nguyen cau truc ban dau
void convertBinaryTreeToBST(Node* root) {
    if (!root) return;
    std::vector<int> vals;
    storeInorder(root, vals);
    std::sort(vals.begin(), vals.end());
    size_t idx = 0;
    assignInorder(root, vals, idx);
}

// Tao chuoi dai dien hinh dang cay (bo qua gia tri nut) de kiem tra giu nguyen cau truc
void getShapeSignature(const Node* root, std::string& sig) {
    if (!root) {
        sig += '#';
        return;
    }
    sig += 'N';
    getShapeSignature(root->left, sig);
    getShapeSignature(root->right, sig);
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, Node* root, const std::vector<int>& expectedInorder) {
    std::vector<int> beforeInorder;
    storeInorder(root, beforeInorder);
    std::string shapeBefore;
    getShapeSignature(root, shapeBefore);

    convertBinaryTreeToBST(root);

    std::vector<int> afterInorder;
    storeInorder(root, afterInorder);
    std::string shapeAfter;
    getShapeSignature(root, shapeAfter);

    std::cout << "Test " << testId << ":\n";
    std::cout << "  Input inorder:    ";
    printVector(beforeInorder);
    std::cout << "\n  Output inorder:   ";
    printVector(afterInorder);
    std::cout << "\n  Expected inorder: ";
    printVector(expectedInorder);
    std::cout << "\n  Shape preserved:  " << (shapeBefore == shapeAfter ? "true" : "false") << "\n\n";

    assert(shapeBefore == shapeAfter);
    assert(afterInorder == expectedInorder);

    deleteTree(root);
}

int main() {
    // Test 1: Cay nhi phan 5 nut co ban
    Node* t1 = new Node(10);
    t1->left = new Node(2);
    t1->right = new Node(7);
    t1->left->left = new Node(8);
    t1->left->right = new Node(4);
    int e1[] = {2, 4, 7, 8, 10};
    runTest(1, t1, std::vector<int>(e1, e1 + 5));

    // Test 2: Cay lech trai chua gia tri am
    Node* t2 = new Node(5);
    t2->left = new Node(-3);
    t2->left->left = new Node(12);
    t2->left->left->left = new Node(0);
    int e2[] = {-3, 0, 5, 12};
    runTest(2, t2, std::vector<int>(e2, e2 + 4));

    // Test 3: Cay 1 nut
    Node* t3 = new Node(42);
    int e3[] = {42};
    runTest(3, t3, std::vector<int>(e3, e3 + 1));

    // Test 4: Cay rong
    runTest(4, nullptr, std::vector<int>());

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

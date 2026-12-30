#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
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

// Xay dung BST can bang tu mang da sap xep trong doan [left, right]
Node* buildBalancedHelper(const std::vector<int>& sortedKeys, int left, int right) {
    if (left > right) {
        return nullptr;
    }
    int mid = left + (right - left) / 2;
    Node* root = new Node(sortedKeys[mid]);
    root->left = buildBalancedHelper(sortedKeys, left, mid - 1);
    root->right = buildBalancedHelper(sortedKeys, mid + 1, right);
    return root;
}

// Xay dung BST can bang tu tap khoa bat ky (sap xep va loai bo trung lap)
Node* constructBalancedBST(std::vector<int> keys) {
    if (keys.empty()) return nullptr;
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    return buildBalancedHelper(keys, 0, static_cast<int>(keys.size()) - 1);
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

// Kiem tra can bang chieu cao (tra ve chieu cao hoac -1 neu mat can bang)
int checkHeightBalanced(const Node* root) {
    if (!root) return 0;
    int lh = checkHeightBalanced(root->left);
    if (lh == -1) return -1;
    int rh = checkHeightBalanced(root->right);
    if (rh == -1) return -1;
    if (std::abs(lh - rh) > 1) return -1;
    return (lh > rh ? lh : rh) + 1;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& keys, const std::vector<int>& expectedSorted) {
    Node* root = constructBalancedBST(keys);

    std::vector<int> actualInorder;
    inorder(root, actualInorder);
    int height = checkHeightBalanced(root);

    std::cout << "Test " << testId << ":\n";
    std::cout << "  Input keys:       ";
    printVector(keys);
    std::cout << "\n  Output inorder:   ";
    printVector(actualInorder);
    std::cout << "\n  Expected inorder: ";
    printVector(expectedSorted);
    std::cout << "\n  Balanced height:  " << height << "\n\n";

    assert(height != -1);
    assert(isValidBST(root, LLONG_MIN, LLONG_MAX));
    assert(actualInorder == expectedSorted);
    deleteTree(root);
}

int main() {
    // Test 1: Mang chua sap xep chuan
    int a1[] = {15, 10, 20, 8, 12, 16, 25};
    int e1[] = {8, 10, 12, 15, 16, 20, 25};
    runTest(1, std::vector<int>(a1, a1 + 7), std::vector<int>(e1, e1 + 7));

    // Test 2: Mang co so am va phan tu trung lap
    int a2[] = {5, -3, 10, 5, -10, 0, -3, 7};
    int e2[] = {-10, -3, 0, 5, 7, 10};
    runTest(2, std::vector<int>(a2, a2 + 8), std::vector<int>(e2, e2 + 6));

    // Test 3: Mang 1 phan tu
    int a3[] = {99};
    int e3[] = {99};
    runTest(3, std::vector<int>(a3, a3 + 1), std::vector<int>(e3, e3 + 1));

    // Test 4: Mang rong
    runTest(4, std::vector<int>(), std::vector<int>());

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

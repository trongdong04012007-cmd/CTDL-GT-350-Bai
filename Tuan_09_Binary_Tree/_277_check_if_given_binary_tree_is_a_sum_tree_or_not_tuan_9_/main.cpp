#include <cassert>
#include <iostream>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void freeTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Kiem tra Sum Tree trong 1 luot duyet hau thu tu O(N)
// subtreeSum luu tong gia tri cua cay con goc root
bool isSumTreeHelper(TreeNode* root, long long& subtreeSum) {
    if (root == nullptr) {
        subtreeSum = 0;
        return true;
    }

    // Nut la luon la mot Sum Tree hop le
    if (root->left == nullptr && root->right == nullptr) {
        subtreeSum = root->val;
        return true;
    }

    long long leftSum = 0;
    long long rightSum = 0;

    if (!isSumTreeHelper(root->left, leftSum) ||
        !isSumTreeHelper(root->right, rightSum)) {
        return false;
    }

    if (static_cast<long long>(root->val) != leftSum + rightSum) {
        return false;
    }

    subtreeSum = static_cast<long long>(root->val) + leftSum + rightSum;
    return true;
}

bool isSumTree(TreeNode* root) {
    long long totalSum = 0;
    return isSumTreeHelper(root, totalSum);
}

int main() {
    // Test 1: Cay Sum Tree hop le (44 = (9+4+5) + (13+6+7))
    {
        TreeNode* root = new TreeNode(44);
        root->left = new TreeNode(9);
        root->right = new TreeNode(13);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(5);
        root->right->left = new TreeNode(6);
        root->right->right = new TreeNode(7);

        bool output = isSumTree(root);
        bool expected = true;
        std::cout << "Test 1\nInput: Tree [44, 9, 13, 4, 5, 6, 7]\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 2: Cay khong phai Sum Tree (nut 3 != 4)
    {
        TreeNode* root = new TreeNode(26);
        root->left = new TreeNode(10);
        root->right = new TreeNode(3);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(6);
        root->right->right = new TreeNode(4);

        bool output = isSumTree(root);
        bool expected = false;
        std::cout << "Test 2\nInput: Tree [26, 10, 3, 4, 6, null, 4]\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Cay co gia tri am hop le va truong hop bien (cay rong, cay 1 nut)
    {
        TreeNode* negRoot = new TreeNode(-2);
        negRoot->left = new TreeNode(-2);
        negRoot->right = new TreeNode(2);
        negRoot->left->left = new TreeNode(-1);
        negRoot->left->right = new TreeNode(-1);

        TreeNode* singleRoot = new TreeNode(7);

        bool outNeg = isSumTree(negRoot);
        bool outSingle = isSumTree(singleRoot);
        bool outEmpty = isSumTree(nullptr);

        std::cout << "Test 3\nInput: Negative SumTree [-2, -2, 2, -1, -1], Single [7], Empty []\nOutput: "
                  << (outNeg ? "true" : "false") << ", "
                  << (outSingle ? "true" : "false") << ", "
                  << (outEmpty ? "true" : "false")
                  << "\nExpected: true, true, true\n\n";

        assert(outNeg == true);
        assert(outSingle == true);
        assert(outEmpty == true);
        freeTree(negRoot);
        freeTree(singleRoot);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

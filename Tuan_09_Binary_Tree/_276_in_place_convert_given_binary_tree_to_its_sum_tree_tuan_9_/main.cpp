#include <cassert>
#include <iostream>
#include <vector>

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

// Chuyen doi tai cho (in-place) cay nhi phan thanh Sum Tree
// Tra ve tong cac nut trong cay con goc root ban dau
int convertToSumTree(TreeNode* root) {
    if (root == nullptr) {
        return 0;
    }

    int leftSum = convertToSumTree(root->left);
    int rightSum = convertToSumTree(root->right);

    int oldVal = root->val;
    root->val = leftSum + rightSum;

    return oldVal + root->val;
}

void collectPreorder(TreeNode* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    out.push_back(root->val);
    collectPreorder(root->left, out);
    collectPreorder(root->right, out);
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan co ban
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->right = new TreeNode(4);
        root->right->left = new TreeNode(5);
        root->right->right = new TreeNode(6);
        root->right->left->left = new TreeNode(7);
        root->right->left->right = new TreeNode(8);

        int totalSum = convertToSumTree(root);
        std::vector<int> output;
        collectPreorder(root, output);
        std::vector<int> expected = {35, 4, 0, 26, 15, 0, 0, 0};

        std::cout << "Test 1\nInput: Preorder [1, 2, 4, 3, 5, 7, 8, 6]\nOutput Preorder: ";
        printVector(output);
        std::cout << " (total = " << totalSum << ")\nExpected Preorder: ";
        printVector(expected);
        std::cout << " (total = 36)\n\n";

        assert(totalSum == 36);
        assert(output == expected);
        freeTree(root);
    }

    // Test 2: Cay co chua gia tri am
    {
        TreeNode* root = new TreeNode(10);
        root->left = new TreeNode(-2);
        root->right = new TreeNode(6);
        root->left->left = new TreeNode(8);
        root->left->right = new TreeNode(-4);
        root->right->left = new TreeNode(7);
        root->right->right = new TreeNode(5);

        int totalSum = convertToSumTree(root);
        std::vector<int> output;
        collectPreorder(root, output);
        std::vector<int> expected = {20, 4, 0, 0, 12, 0, 0};

        std::cout << "Test 2\nInput: Preorder [10, -2, 8, -4, 6, 7, 5]\nOutput Preorder: ";
        printVector(output);
        std::cout << " (total = " << totalSum << ")\nExpected Preorder: ";
        printVector(expected);
        std::cout << " (total = 30)\n\n";

        assert(totalSum == 30);
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Truong hop bien - cay rong va cay 1 nut
    {
        TreeNode* emptyRoot = nullptr;
        int sumEmpty = convertToSumTree(emptyRoot);
        std::vector<int> outEmpty;
        collectPreorder(emptyRoot, outEmpty);
        std::vector<int> expectedEmpty;

        TreeNode* singleRoot = new TreeNode(10);
        int sumSingle = convertToSumTree(singleRoot);
        std::vector<int> outSingle;
        collectPreorder(singleRoot, outSingle);
        std::vector<int> expectedSingle = {0};

        std::cout << "Test 3\nInput: Empty tree & Single-node tree [10]\nOutput: ";
        printVector(outEmpty);
        std::cout << " & ";
        printVector(outSingle);
        std::cout << "\nExpected: ";
        printVector(expectedEmpty);
        std::cout << " & ";
        printVector(expectedSingle);
        std::cout << "\n\n";

        assert(sumEmpty == 0);
        assert(outEmpty == expectedEmpty);
        assert(sumSingle == 10);
        assert(outSingle == expectedSingle);
        freeTree(singleRoot);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

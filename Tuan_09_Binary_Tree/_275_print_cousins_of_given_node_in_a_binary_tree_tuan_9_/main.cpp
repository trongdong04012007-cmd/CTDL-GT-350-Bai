#include <cassert>
#include <iostream>
#include <queue>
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

// Tim tat ca cac anh em ho (cousins) cua nut co gia tri target bang BFS 1 luot
std::vector<int> findCousins(TreeNode* root, int target) {
    std::vector<int> result;
    if (root == nullptr || root->val == target) {
        return result;
    }

    std::queue<TreeNode*> q;
    q.push(root);
    bool found = false;

    while (!q.empty() && !found) {
        size_t levelSize = q.size();
        for (size_t i = 0; i < levelSize; ++i) {
            TreeNode* curr = q.front();
            q.pop();

            // Neu curr la cha cua target thi khong day ca 2 con cua curr vao hang doi
            bool isParentOfTarget =
                (curr->left != nullptr && curr->left->val == target) ||
                (curr->right != nullptr && curr->right->val == target);

            if (isParentOfTarget) {
                found = true;
            } else {
                if (curr->left != nullptr) {
                    q.push(curr->left);
                }
                if (curr->right != nullptr) {
                    q.push(curr->right);
                }
            }
        }
    }

    // Neu da tim thay, tat ca cac nut con lai trong hang doi chinh la anh em ho cua target
    if (found) {
        while (!q.empty()) {
            result.push_back(q.front()->val);
            q.pop();
        }
    }

    return result;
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
    // Test 1: Cay day du [1..7], tim anh em ho cua 5
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(5);
        root->right->left = new TreeNode(6);
        root->right->right = new TreeNode(7);

        std::vector<int> expected = {6, 7};
        std::vector<int> output = findCousins(root, 5);

        std::cout << "Test 1\nInput: Tree [1..7], target = 5\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 2: Cay khong doi xung, nut 4 chi co 1 anh em ho la 6
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(5);
        root->right->right = new TreeNode(6);

        std::vector<int> expected = {6};
        std::vector<int> output = findCousins(root, 4);

        std::cout << "Test 2\nInput: Asymmetric tree [1, 2, 3, 4, 5, null, 6], target = 4\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Truong hop bien - nut goc, nut chi co anh em ruot, nut khong ton tai, cay rong
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);

        std::vector<int> expectedEmpty;
        std::vector<int> outRoot = findCousins(root, 1);
        std::vector<int> outNoCousin = findCousins(root, 2);
        std::vector<int> outMissing = findCousins(root, 99);
        std::vector<int> outEmptyTree = findCousins(nullptr, 1);

        std::cout << "Test 3\nInput: Edge cases (root=1, level1=2, missing=99, empty tree)\nOutput: ";
        printVector(outRoot);
        std::cout << ", ";
        printVector(outNoCousin);
        std::cout << ", ";
        printVector(outMissing);
        std::cout << ", ";
        printVector(outEmptyTree);
        std::cout << "\nExpected: [], [], [], []\n\n";

        assert(outRoot == expectedEmpty);
        assert(outNoCousin == expectedEmpty);
        assert(outMissing == expectedEmpty);
        assert(outEmptyTree == expectedEmpty);
        freeTree(root);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

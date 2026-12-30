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

struct NodeInfo {
    TreeNode* parent;
    int level;
    bool found;

    NodeInfo() : parent(nullptr), level(-1), found(false) {}
};

// Duyet DFS 1 lan de tim nut cha va do sau (level) cua ca 2 gia tri a va b
void findNodesInfo(TreeNode* curr, TreeNode* parent, int level,
                   int a, int b, NodeInfo& infoA, NodeInfo& infoB) {
    if (curr == nullptr) {
        return;
    }

    if (curr->val == a) {
        infoA.parent = parent;
        infoA.level = level;
        infoA.found = true;
    }
    if (curr->val == b) {
        infoB.parent = parent;
        infoB.level = level;
        infoB.found = true;
    }

    // Dung som neu da tim thay ca 2 nut
    if (infoA.found && infoB.found) {
        return;
    }

    findNodesInfo(curr->left, curr, level + 1, a, b, infoA, infoB);
    findNodesInfo(curr->right, curr, level + 1, a, b, infoA, infoB);
}

// Kiem tra hai nut co gia tri a va b co phai la anh em ho (cousins) hay khong
bool areCousins(TreeNode* root, int a, int b) {
    if (root == nullptr || a == b) {
        return false;
    }

    NodeInfo infoA;
    NodeInfo infoB;
    findNodesInfo(root, nullptr, 0, a, b, infoA, infoB);

    if (!infoA.found || !infoB.found) {
        return false;
    }

    // Hai nut la anh em ho khi cung tang nhung khac nut cha
    return (infoA.level == infoB.level) && (infoA.parent != infoB.parent);
}

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(7);

    // Test 1: Hai nut cung tang nhung khac cha (4 va 6) -> true
    {
        bool output = areCousins(root, 4, 6);
        bool expected = true;
        std::cout << "Test 1\nInput: Tree [1..7], a = 4, b = 6\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
    }

    // Test 2: Hai nut cung tang nhung cung cha (4 va 5 la anh em ruot) -> false
    {
        bool output = areCousins(root, 4, 5);
        bool expected = false;
        std::cout << "Test 2\nInput: Tree [1..7], a = 4, b = 5\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
    }

    // Test 3: Hai nut khac tang (2 va 6) -> false
    {
        bool output = areCousins(root, 2, 6);
        bool expected = false;
        std::cout << "Test 3\nInput: Tree [1..7], a = 2, b = 6\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
    }

    // Test 4: Truong hop bien - nut khong ton tai hoac cay rong -> false
    {
        bool outputMissing = areCousins(root, 4, 99);
        bool outputEmpty = areCousins(nullptr, 1, 2);
        bool expected = false;
        std::cout << "Test 4\nInput: Missing node (4, 99) & Empty tree\nOutput: "
                  << (outputMissing ? "true" : "false") << " & "
                  << (outputEmpty ? "true" : "false")
                  << "\nExpected: false & false\n\n";
        assert(outputMissing == expected);
        assert(outputEmpty == expected);
    }

    freeTree(root);
    std::cout << "All tests passed!" << std::endl;
    return 0;
}

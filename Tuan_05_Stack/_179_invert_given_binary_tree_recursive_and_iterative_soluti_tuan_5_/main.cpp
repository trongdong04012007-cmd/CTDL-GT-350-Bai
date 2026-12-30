#include <iostream>
#include <vector>
#include <stack>
#include <queue>
#include <algorithm>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

TreeNode* cloneTree(TreeNode* root) {
    if (!root) return nullptr;
    TreeNode* node = new TreeNode(root->val);
    node->left = cloneTree(root->left);
    node->right = cloneTree(root->right);
    return node;
}

bool areIdentical(TreeNode* a, TreeNode* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    return a->val == b->val && areIdentical(a->left, b->left) && areIdentical(a->right, b->right);
}

// Dao nguoc cay nhi phan bang de quy
TreeNode* invertRecursive(TreeNode* root) {
    if (!root) return nullptr;
    std::swap(root->left, root->right);
    invertRecursive(root->left);
    invertRecursive(root->right);
    return root;
}

// Dao nguoc cay nhi phan khong de quy bang Stack (DFS)
TreeNode* invertIterativeStack(TreeNode* root) {
    if (!root) return nullptr;
    std::stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* curr = st.top();
        st.pop();
        std::swap(curr->left, curr->right);

        if (curr->left) st.push(curr->left);
        if (curr->right) st.push(curr->right);
    }
    return root;
}

// Dao nguoc cay nhi phan khong de quy bang Queue (BFS)
TreeNode* invertIterativeQueue(TreeNode* root) {
    if (!root) return nullptr;
    std::queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop();
        std::swap(curr->left, curr->right);

        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    return root;
}

void preorderCollect(TreeNode* root, std::vector<int>& out) {
    if (!root) return;
    out.push_back(root->val);
    preorderCollect(root->left, out);
    preorderCollect(root->right, out);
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
    // Test 1: Cay nhi phan day du 3 tang
    //       1                 1
    //     /   \             /   \
    //    2     3    ==>    3     2
    //   / \   / \         / \   / \
    //  4   5 6   7       7   6 5   4
    TreeNode* orig1 = new TreeNode(1);
    orig1->left = new TreeNode(2);
    orig1->right = new TreeNode(3);
    orig1->left->left = new TreeNode(4);
    orig1->left->right = new TreeNode(5);
    orig1->right->left = new TreeNode(6);
    orig1->right->right = new TreeNode(7);

    TreeNode* exp1 = new TreeNode(1);
    exp1->left = new TreeNode(3);
    exp1->right = new TreeNode(2);
    exp1->left->left = new TreeNode(7);
    exp1->left->right = new TreeNode(6);
    exp1->right->left = new TreeNode(5);
    exp1->right->right = new TreeNode(4);

    TreeNode* rec1 = invertRecursive(cloneTree(orig1));
    TreeNode* stk1 = invertIterativeStack(cloneTree(orig1));
    TreeNode* que1 = invertIterativeQueue(cloneTree(orig1));

    std::vector<int> outPre1, expPre1;
    preorderCollect(stk1, outPre1);
    preorderCollect(exp1, expPre1);

    std::cout << "Test 1 (Full binary tree):\n";
    std::cout << "  Input preorder:    [1, 2, 4, 5, 3, 6, 7]\n";
    std::cout << "  Output preorder:   "; printVector(outPre1); std::cout << "\n";
    std::cout << "  Expected preorder: "; printVector(expPre1); std::cout << "\n";
    assert(areIdentical(rec1, exp1));
    assert(areIdentical(stk1, exp1));
    assert(areIdentical(que1, exp1));

    deleteTree(orig1);
    deleteTree(exp1);
    deleteTree(rec1);
    deleteTree(stk1);
    deleteTree(que1);

    // Test 2: Cay rong va cay 1 nut
    TreeNode* singleOrig = new TreeNode(10);
    TreeNode* singleExp = new TreeNode(10);
    TreeNode* singleRec = invertRecursive(cloneTree(singleOrig));
    TreeNode* singleStk = invertIterativeStack(cloneTree(singleOrig));
    TreeNode* singleQue = invertIterativeQueue(cloneTree(singleOrig));

    std::cout << "Test 2 (Empty and single-node trees):\n";
    std::cout << "  Input: [] and [10]\n";
    std::cout << "  Output: [] and [10]\n";
    std::cout << "  Expected: [] and [10]\n";
    assert(invertRecursive(nullptr) == nullptr);
    assert(invertIterativeStack(nullptr) == nullptr);
    assert(invertIterativeQueue(nullptr) == nullptr);
    assert(areIdentical(singleRec, singleExp));
    assert(areIdentical(singleStk, singleExp));
    assert(areIdentical(singleQue, singleExp));

    deleteTree(singleOrig);
    deleteTree(singleExp);
    deleteTree(singleRec);
    deleteTree(singleStk);
    deleteTree(singleQue);

    // Test 3: Cay bat doi xung co gia tri am
    //       0                  0
    //     /   \              /   \
    //   -1     2    ==>     2    -1
    //     \   /              \   /
    //     -3 4                4 -3
    TreeNode* orig3 = new TreeNode(0);
    orig3->left = new TreeNode(-1);
    orig3->right = new TreeNode(2);
    orig3->left->right = new TreeNode(-3);
    orig3->right->left = new TreeNode(4);

    TreeNode* exp3 = new TreeNode(0);
    exp3->left = new TreeNode(2);
    exp3->right = new TreeNode(-1);
    exp3->left->right = new TreeNode(4);
    exp3->right->left = new TreeNode(-3);

    TreeNode* rec3 = invertRecursive(cloneTree(orig3));
    TreeNode* stk3 = invertIterativeStack(cloneTree(orig3));
    TreeNode* que3 = invertIterativeQueue(cloneTree(orig3));

    std::vector<int> outPre3, expPre3;
    preorderCollect(que3, outPre3);
    preorderCollect(exp3, expPre3);

    std::cout << "Test 3 (Asymmetric tree with negative values):\n";
    std::cout << "  Input preorder:    [0, -1, -3, 2, 4]\n";
    std::cout << "  Output preorder:   "; printVector(outPre3); std::cout << "\n";
    std::cout << "  Expected preorder: "; printVector(expPre3); std::cout << "\n";
    assert(areIdentical(rec3, exp3));
    assert(areIdentical(stk3, exp3));
    assert(areIdentical(que3, exp3));

    deleteTree(orig3);
    deleteTree(exp3);
    deleteTree(rec3);
    deleteTree(stk3);
    deleteTree(que3);

    std::cout << "All tests passed!\n";
    return 0;
}

#include <iostream>
#include <vector>
#include <stack>
#include <cassert>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Duyet Preorder bang de quy (Root -> Left -> Right)
void preorderRecursiveHelper(TreeNode* root, std::vector<int>& out) {
    if (!root) return;
    out.push_back(root->val);
    preorderRecursiveHelper(root->left, out);
    preorderRecursiveHelper(root->right, out);
}

std::vector<int> preorderRecursive(TreeNode* root) {
    std::vector<int> out;
    preorderRecursiveHelper(root, out);
    return out;
}

// Duyet Preorder khong de quy bang Stack
std::vector<int> preorderIterative(TreeNode* root) {
    std::vector<int> out;
    if (!root) return out;

    std::stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* curr = st.top();
        st.pop();
        out.push_back(curr->val);

        // Day nhanh phai truoc de nhanh trai duoc lay ra truoc (LIFO)
        if (curr->right) st.push(curr->right);
        if (curr->left) st.push(curr->left);
    }
    return out;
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
    // Test 1: Cay nhi phan tong quat
    //         1
    //       /   \
    //      2     3
    //     /     / \
    //    4     5   6
    //         / \
    //        7   8
    TreeNode* t1 = new TreeNode(1);
    t1->left = new TreeNode(2);
    t1->right = new TreeNode(3);
    t1->left->left = new TreeNode(4);
    t1->right->left = new TreeNode(5);
    t1->right->right = new TreeNode(6);
    t1->right->left->left = new TreeNode(7);
    t1->right->left->right = new TreeNode(8);

    std::vector<int> expected1 = {1, 2, 4, 3, 5, 7, 8, 6};
    std::vector<int> rec1 = preorderRecursive(t1);
    std::vector<int> itr1 = preorderIterative(t1);

    std::cout << "Test 1 (Standard tree):\n";
    std::cout << "  Input: tree [1, 2, 3, 4, null, 5, 6, null, null, 7, 8]\n";
    std::cout << "  Output (Recursive): "; printVector(rec1); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr1); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected1); std::cout << "\n";
    assert(rec1 == expected1);
    assert(itr1 == expected1);
    deleteTree(t1);

    // Test 2: Truong hop bien - Cay rong va cay 1 nut
    TreeNode* t2Empty = nullptr;
    TreeNode* t2Single = new TreeNode(42);
    std::vector<int> expected2Empty;
    std::vector<int> expected2Single = {42};

    std::vector<int> rec2Empty = preorderRecursive(t2Empty);
    std::vector<int> itr2Empty = preorderIterative(t2Empty);
    std::vector<int> rec2Single = preorderRecursive(t2Single);
    std::vector<int> itr2Single = preorderIterative(t2Single);

    std::cout << "Test 2 (Empty and single-node trees):\n";
    std::cout << "  Input: [] and [42]\n";
    std::cout << "  Output Empty:  "; printVector(itr2Empty); std::cout << "\n";
    std::cout << "  Output Single: "; printVector(itr2Single); std::cout << "\n";
    std::cout << "  Expected:      [] and [42]\n";
    assert(rec2Empty == expected2Empty && itr2Empty == expected2Empty);
    assert(rec2Single == expected2Single && itr2Single == expected2Single);
    deleteTree(t2Single);

    // Test 3: Cay lech co gia tri am va trung lap
    //    -10
    //       \
    //        5
    //       /
    //     -3
    //       \
    //        5
    TreeNode* t3 = new TreeNode(-10);
    t3->right = new TreeNode(5);
    t3->right->left = new TreeNode(-3);
    t3->right->left->right = new TreeNode(5);

    std::vector<int> expected3 = {-10, 5, -3, 5};
    std::vector<int> rec3 = preorderRecursive(t3);
    std::vector<int> itr3 = preorderIterative(t3);

    std::cout << "Test 3 (Skewed tree with negatives & duplicates):\n";
    std::cout << "  Input: -10 -> R:5 -> L:-3 -> R:5\n";
    std::cout << "  Output (Recursive): "; printVector(rec3); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr3); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected3); std::cout << "\n";
    assert(rec3 == expected3);
    assert(itr3 == expected3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

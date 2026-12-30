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

// Duyet Postorder bang de quy (Left -> Right -> Root)
void postorderRecursiveHelper(TreeNode* root, std::vector<int>& out) {
    if (!root) return;
    postorderRecursiveHelper(root->left, out);
    postorderRecursiveHelper(root->right, out);
    out.push_back(root->val);
}

std::vector<int> postorderRecursive(TreeNode* root) {
    std::vector<int> out;
    postorderRecursiveHelper(root, out);
    return out;
}

// Duyet Postorder khong de quy bang 1 Stack va bien lastVisited
std::vector<int> postorderIterative(TreeNode* root) {
    std::vector<int> out;
    std::stack<TreeNode*> st;
    TreeNode* curr = root;
    TreeNode* lastVisited = nullptr;

    while (curr != nullptr || !st.empty()) {
        // Di sau nhat ve phia nhanh trai
        if (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        } else {
            TreeNode* peekNode = st.top();
            // Neu co nhanh phai chua duoc tham thi chuyen sang nhanh phai
            if (peekNode->right != nullptr && lastVisited != peekNode->right) {
                curr = peekNode->right;
            } else {
                out.push_back(peekNode->val);
                lastVisited = peekNode;
                st.pop();
            }
        }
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

    std::vector<int> expected1 = {4, 2, 7, 8, 5, 6, 3, 1};
    std::vector<int> rec1 = postorderRecursive(t1);
    std::vector<int> itr1 = postorderIterative(t1);

    std::cout << "Test 1 (Standard tree):\n";
    std::cout << "  Input: tree [1, 2, 3, 4, null, 5, 6, null, null, 7, 8]\n";
    std::cout << "  Output (Recursive): "; printVector(rec1); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr1); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected1); std::cout << "\n";
    assert(rec1 == expected1);
    assert(itr1 == expected1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    TreeNode* t2Empty = nullptr;
    TreeNode* t2Single = new TreeNode(99);
    std::vector<int> expected2Empty;
    std::vector<int> expected2Single = {99};

    std::vector<int> rec2Empty = postorderRecursive(t2Empty);
    std::vector<int> itr2Empty = postorderIterative(t2Empty);
    std::vector<int> rec2Single = postorderRecursive(t2Single);
    std::vector<int> itr2Single = postorderIterative(t2Single);

    std::cout << "Test 2 (Empty and single-node trees):\n";
    std::cout << "  Input: [] and [99]\n";
    std::cout << "  Output Empty:  "; printVector(itr2Empty); std::cout << "\n";
    std::cout << "  Output Single: "; printVector(itr2Single); std::cout << "\n";
    std::cout << "  Expected:      [] and [99]\n";
    assert(rec2Empty == expected2Empty && itr2Empty == expected2Empty);
    assert(rec2Single == expected2Single && itr2Single == expected2Single);
    deleteTree(t2Single);

    // Test 3: Cay lech zig-zag voi so am va gia tri trung lap
    //     -5
    //    /
    //  -5
    //    \
    //     0
    //    /
    //  10
    TreeNode* t3 = new TreeNode(-5);
    t3->left = new TreeNode(-5);
    t3->left->right = new TreeNode(0);
    t3->left->right->left = new TreeNode(10);

    std::vector<int> expected3 = {10, 0, -5, -5};
    std::vector<int> rec3 = postorderRecursive(t3);
    std::vector<int> itr3 = postorderIterative(t3);

    std::cout << "Test 3 (Zig-zag skewed tree with negatives & duplicates):\n";
    std::cout << "  Input: -5 -> L:-5 -> R:0 -> L:10\n";
    std::cout << "  Output (Recursive): "; printVector(rec3); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr3); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected3); std::cout << "\n";
    assert(rec3 == expected3);
    assert(itr3 == expected3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

#include <iostream>
#include <vector>
#include <stack>
#include <unordered_map>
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

// Thu thap cac duong di tu nut la den nut goc bang Stack (Iterative DFS)
std::vector<std::vector<int>> leafToRootPathsIterative(TreeNode* root) {
    std::vector<std::vector<int>> paths;
    if (!root) return paths;

    std::stack<TreeNode*> st;
    std::unordered_map<TreeNode*, TreeNode*> parent;
    st.push(root);
    parent[root] = nullptr;

    while (!st.empty()) {
        TreeNode* curr = st.top();
        st.pop();

        // Neu la nut la thi truy nguoc theo con tro parent de lay duong di ve goc
        if (!curr->left && !curr->right) {
            std::vector<int> path;
            TreeNode* node = curr;
            while (node != nullptr) {
                path.push_back(node->val);
                node = parent[node];
            }
            paths.push_back(path);
        }

        // Day phai truoc, trai sau de duyet nut la theo thu tu tu trai sang phai
        if (curr->right) {
            parent[curr->right] = curr;
            st.push(curr->right);
        }
        if (curr->left) {
            parent[curr->left] = curr;
            st.push(curr->left);
        }
    }
    return paths;
}

void printPaths(const std::vector<std::vector<int>>& paths) {
    std::cout << "[";
    for (size_t i = 0; i < paths.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "[";
        for (size_t j = 0; j < paths[i].size(); ++j) {
            if (j > 0) std::cout << " -> ";
            std::cout << paths[i][j];
        }
        std::cout << "]";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan nhieu nut la
    //          1
    //        /   \
    //       2     3
    //      / \   / \
    //     4   5 6   7
    //          / \
    //         8   9
    TreeNode* t1 = new TreeNode(1);
    t1->left = new TreeNode(2);
    t1->right = new TreeNode(3);
    t1->left->left = new TreeNode(4);
    t1->left->right = new TreeNode(5);
    t1->right->left = new TreeNode(6);
    t1->right->right = new TreeNode(7);
    t1->right->left->left = new TreeNode(8);
    t1->right->left->right = new TreeNode(9);

    std::vector<std::vector<int>> expected1 = {
        {4, 2, 1},
        {5, 2, 1},
        {8, 6, 3, 1},
        {9, 6, 3, 1},
        {7, 3, 1}
    };
    std::vector<std::vector<int>> out1 = leafToRootPathsIterative(t1);

    std::cout << "Test 1 (Standard tree with 5 leaves):\n";
    std::cout << "  Input: tree [1..9]\n";
    std::cout << "  Output:   "; printPaths(out1); std::cout << "\n";
    std::cout << "  Expected: "; printPaths(expected1); std::cout << "\n";
    assert(out1 == expected1);
    deleteTree(t1);

    // Test 2: Cay rong va cay chi co 1 nut
    TreeNode* t2Single = new TreeNode(7);
    std::vector<std::vector<int>> expected2Empty;
    std::vector<std::vector<int>> expected2Single = {{7}};

    std::vector<std::vector<int>> out2Empty = leafToRootPathsIterative(nullptr);
    std::vector<std::vector<int>> out2Single = leafToRootPathsIterative(t2Single);

    std::cout << "Test 2 (Empty and single-node trees):\n";
    std::cout << "  Input: [] and [7]\n";
    std::cout << "  Output Empty:  "; printPaths(out2Empty); std::cout << "\n";
    std::cout << "  Output Single: "; printPaths(out2Single); std::cout << "\n";
    std::cout << "  Expected:      [] and [[7]]\n";
    assert(out2Empty == expected2Empty);
    assert(out2Single == expected2Single);
    deleteTree(t2Single);

    // Test 3: Cay suy bien (1 nut la) voi so am va gia tri trung lap
    //     -1
    //    /
    //  -1
    //    \
    //     5
    TreeNode* t3 = new TreeNode(-1);
    t3->left = new TreeNode(-1);
    t3->left->right = new TreeNode(5);

    std::vector<std::vector<int>> expected3 = {{5, -1, -1}};
    std::vector<std::vector<int>> out3 = leafToRootPathsIterative(t3);

    std::cout << "Test 3 (Degenerate tree with negative & duplicate values):\n";
    std::cout << "  Input: -1 -> L:-1 -> R:5\n";
    std::cout << "  Output:   "; printPaths(out3); std::cout << "\n";
    std::cout << "  Expected: "; printPaths(expected3); std::cout << "\n";
    assert(out3 == expected3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

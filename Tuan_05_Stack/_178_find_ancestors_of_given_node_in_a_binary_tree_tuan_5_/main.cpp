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

void deleteTree(TreeNode* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Tim to tien cua nut target bang de quy (tra ve thu tu tu cha gan nhat den goc)
bool findAncestorsRecursiveHelper(TreeNode* root, int target, std::vector<int>& ancestors) {
    if (!root) return false;
    if (root->val == target) return true;

    if (findAncestorsRecursiveHelper(root->left, target, ancestors) ||
        findAncestorsRecursiveHelper(root->right, target, ancestors)) {
        ancestors.push_back(root->val);
        return true;
    }
    return false;
}

std::vector<int> findAncestorsRecursive(TreeNode* root, int target) {
    std::vector<int> ancestors;
    findAncestorsRecursiveHelper(root, target, ancestors);
    return ancestors;
}

// Tim to tien bang Stack (duyet Postorder khong de quy; khi gap target, stack chinh la duong di tu goc)
std::vector<int> findAncestorsIterative(TreeNode* root, int target) {
    std::vector<int> ancestors;
    if (!root) return ancestors;

    std::stack<TreeNode*> st;
    TreeNode* curr = root;
    TreeNode* lastVisited = nullptr;

    while (curr != nullptr || !st.empty()) {
        if (curr != nullptr) {
            if (curr->val == target) {
                // Cac phan tu hien co trong stack tu dinh xuong day la to tien tu cha gan nhat den goc
                while (!st.empty()) {
                    ancestors.push_back(st.top()->val);
                    st.pop();
                }
                return ancestors;
            }
            st.push(curr);
            curr = curr->left;
        } else {
            TreeNode* peekNode = st.top();
            if (peekNode->right != nullptr && lastVisited != peekNode->right) {
                curr = peekNode->right;
            } else {
                lastVisited = peekNode;
                st.pop();
            }
        }
    }
    return ancestors;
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
    //          1
    //        /   \
    //       2     3
    //      / \   / \
    //     4   5 6   7
    //          /
    //         8
    TreeNode* t1 = new TreeNode(1);
    t1->left = new TreeNode(2);
    t1->right = new TreeNode(3);
    t1->left->left = new TreeNode(4);
    t1->left->right = new TreeNode(5);
    t1->right->left = new TreeNode(6);
    t1->right->right = new TreeNode(7);
    t1->right->left->left = new TreeNode(8);

    std::vector<int> expected1 = {6, 3, 1};
    std::vector<int> rec1 = findAncestorsRecursive(t1, 8);
    std::vector<int> itr1 = findAncestorsIterative(t1, 8);

    std::cout << "Test 1 (Target node 8 in standard tree):\n";
    std::cout << "  Input: tree [1..8], target = 8\n";
    std::cout << "  Output (Recursive): "; printVector(rec1); std::cout << "\n";
    std::cout << "  Output (Iterative): "; printVector(itr1); std::cout << "\n";
    std::cout << "  Expected:           "; printVector(expected1); std::cout << "\n";
    assert(rec1 == expected1 && itr1 == expected1);

    // Test 2: Truong hop bien - Target la nut goc hoac cay rong
    std::vector<int> expected2;
    std::vector<int> rec2Root = findAncestorsRecursive(t1, 1);
    std::vector<int> itr2Root = findAncestorsIterative(t1, 1);
    std::vector<int> rec2Empty = findAncestorsRecursive(nullptr, 5);
    std::vector<int> itr2Empty = findAncestorsIterative(nullptr, 5);

    std::cout << "Test 2 (Target is root & empty tree):\n";
    std::cout << "  Input: target = 1 (root), and empty tree target = 5\n";
    std::cout << "  Output (Root):  "; printVector(itr2Root); std::cout << "\n";
    std::cout << "  Output (Empty): "; printVector(itr2Empty); std::cout << "\n";
    std::cout << "  Expected:       [] and []\n";
    assert(rec2Root == expected2 && itr2Root == expected2);
    assert(rec2Empty == expected2 && itr2Empty == expected2);
    deleteTree(t1);

    // Test 3: Target khong ton tai & cay co gia tri am
    //       -1
    //      /  \
    //    -2   -3
    //      \
    //      -4
    TreeNode* t3 = new TreeNode(-1);
    t3->left = new TreeNode(-2);
    t3->right = new TreeNode(-3);
    t3->left->right = new TreeNode(-4);

    std::vector<int> expected3Found = {-2, -1};
    std::vector<int> expected3Missing;
    std::vector<int> rec3Found = findAncestorsRecursive(t3, -4);
    std::vector<int> itr3Found = findAncestorsIterative(t3, -4);
    std::vector<int> rec3Miss = findAncestorsRecursive(t3, 99);
    std::vector<int> itr3Miss = findAncestorsIterative(t3, 99);

    std::cout << "Test 3 (Negative values & non-existent target):\n";
    std::cout << "  Input: negative tree [-1,-2,-3,-4], targets = -4 and 99\n";
    std::cout << "  Output (target -4): "; printVector(itr3Found); std::cout << "\n";
    std::cout << "  Output (target 99): "; printVector(itr3Miss); std::cout << "\n";
    std::cout << "  Expected:           [-2, -1] and []\n";
    assert(rec3Found == expected3Found && itr3Found == expected3Found);
    assert(rec3Miss == expected3Missing && itr3Miss == expected3Missing);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

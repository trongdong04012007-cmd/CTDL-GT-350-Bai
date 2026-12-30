#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <utility>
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

// Tim hinh chieu day (Bottom View) bang BFS + Horizontal Distance (HD)
std::vector<int> bottomView(TreeNode* root) {
    std::vector<int> result;
    if (root == nullptr) {
        return result;
    }

    // map luu cap (HD -> gia tri nut cuoi cung o HD do theo thu tu BFS)
    std::map<int, int> hdMap;
    std::queue<std::pair<TreeNode*, int> > q;
    q.push(std::make_pair(root, 0));

    while (!q.empty()) {
        std::pair<TreeNode*, int> current = q.front();
        q.pop();

        TreeNode* node = current.first;
        int hd = current.second;

        // Ghi de gia tri tai HD de nut thap hon (hoac ben phai hon cung muc) duoc giu lai
        hdMap[hd] = node->val;

        if (node->left != nullptr) {
            q.push(std::make_pair(node->left, hd - 1));
        }
        if (node->right != nullptr) {
            q.push(std::make_pair(node->right, hd + 1));
        }
    }

    for (std::map<int, int>::const_iterator it = hdMap.begin(); it != hdMap.end(); ++it) {
        result.push_back(it->second);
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
    // Test 1: Cay nhi phan co ban voi nhieu nut trung HD
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->right = new TreeNode(4);
        root->right->left = new TreeNode(5);
        root->right->right = new TreeNode(6);
        root->right->left->right = new TreeNode(7);
        root->right->right->right = new TreeNode(8);

        std::vector<int> expected = {2, 5, 7, 6, 8};
        std::vector<int> output = bottomView(root);

        std::cout << "Test 1\nInput: Tree [1, 2, 3, null, 4, 5, 6, null, null, null, 7, null, 8]\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 2: Cay co nut con ghi de nhieu tang
    {
        TreeNode* root = new TreeNode(20);
        root->left = new TreeNode(8);
        root->right = new TreeNode(22);
        root->left->left = new TreeNode(5);
        root->left->right = new TreeNode(3);
        root->right->left = new TreeNode(4);
        root->right->right = new TreeNode(25);
        root->left->right->left = new TreeNode(10);
        root->left->right->right = new TreeNode(14);

        std::vector<int> expected = {5, 10, 4, 14, 25};
        std::vector<int> output = bottomView(root);

        std::cout << "Test 2\nInput: Tree [20, 8, 22, 5, 3, 4, 25, null, null, 10, 14]\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Truong hop bien - cay rong va cay 1 nut
    {
        TreeNode* emptyRoot = nullptr;
        std::vector<int> expectedEmpty;
        std::vector<int> outputEmpty = bottomView(emptyRoot);

        TreeNode* singleRoot = new TreeNode(42);
        std::vector<int> expectedSingle = {42};
        std::vector<int> outputSingle = bottomView(singleRoot);

        std::cout << "Test 3\nInput: Empty tree & Single-node tree [42]\nOutput: ";
        printVector(outputEmpty);
        std::cout << " & ";
        printVector(outputSingle);
        std::cout << "\nExpected: ";
        printVector(expectedEmpty);
        std::cout << " & ";
        printVector(expectedSingle);
        std::cout << "\n\n";

        assert(outputEmpty == expectedEmpty);
        assert(outputSingle == expectedSingle);
        freeTree(singleRoot);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

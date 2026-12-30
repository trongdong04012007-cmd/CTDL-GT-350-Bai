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

// Tim hinh chieu dinh (Top View) bang BFS + Horizontal Distance (HD)
std::vector<int> topView(TreeNode* root) {
    std::vector<int> result;
    if (root == nullptr) {
        return result;
    }

    // map luu cap (HD -> gia tri nut dau tien nhin thay tu tren xuong)
    std::map<int, int> hdMap;
    std::queue<std::pair<TreeNode*, int> > q;
    q.push(std::make_pair(root, 0));

    while (!q.empty()) {
        std::pair<TreeNode*, int> current = q.front();
        q.pop();

        TreeNode* node = current.first;
        int hd = current.second;

        // Chi luu nut dau tien xuat hien tai HD (tang nong nhat)
        if (hdMap.find(hd) == hdMap.end()) {
            hdMap[hd] = node->val;
        }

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
    // Test 1: Cay nhi phan co ban
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->right = new TreeNode(4);
        root->right->left = new TreeNode(5);
        root->right->right = new TreeNode(6);
        root->right->left->right = new TreeNode(7);

        std::vector<int> expected = {2, 1, 3, 6};
        std::vector<int> output = topView(root);

        std::cout << "Test 1\nInput: Tree [1, 2, 3, null, 4, 5, 6, null, null, null, 7]\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 2: Nut o tang sau vuot ra ngoai HD nhin thay tu dinh
    {
        TreeNode* root = new TreeNode(1);
        root->right = new TreeNode(2);
        root->right->left = new TreeNode(3);
        root->right->left->left = new TreeNode(4);
        root->right->left->left->left = new TreeNode(5);

        std::vector<int> expected = {5, 4, 1, 2};
        std::vector<int> output = topView(root);

        std::cout << "Test 2\nInput: Tree [1, null, 2, 3, null, 4, null, 5]\nOutput: ";
        printVector(output);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";
        assert(output == expected);
        freeTree(root);
    }

    // Test 3: Truong hop bien - cay rong va cay 1 nut am
    {
        TreeNode* emptyRoot = nullptr;
        std::vector<int> expectedEmpty;
        std::vector<int> outputEmpty = topView(emptyRoot);

        TreeNode* singleRoot = new TreeNode(-15);
        std::vector<int> expectedSingle = {-15};
        std::vector<int> outputSingle = topView(singleRoot);

        std::cout << "Test 3\nInput: Empty tree & Single-node tree [-15]\nOutput: ";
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

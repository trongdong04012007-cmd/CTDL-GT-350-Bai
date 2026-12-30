#include <cassert>
#include <iostream>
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

// Dai dien moi token trong day Preorder: (true, val) la nut that, (false, 0) la nut null
typedef std::pair<bool, int> Token;

// Tuan tu hoa cay theo thu tu Preorder co danh dau nut rong (nullptr)
void serializePreorder(TreeNode* root, std::vector<Token>& out) {
    if (root == nullptr) {
        out.push_back(std::make_pair(false, 0));
        return;
    }
    out.push_back(std::make_pair(true, root->val));
    serializePreorder(root->left, out);
    serializePreorder(root->right, out);
}

// Xay dung bang LPS (Longest Prefix Suffix) cho thuat toan KMP
std::vector<int> buildLPS(const std::vector<Token>& pattern) {
    size_t m = pattern.size();
    std::vector<int> lps(m, 0);
    int len = 0;
    size_t i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            ++len;
            lps[i] = len;
            ++i;
        } else if (len != 0) {
            len = lps[len - 1];
        } else {
            lps[i] = 0;
            ++i;
        }
    }
    return lps;
}

// Tim kiem mang con pattern trong text bang KMP trong O(N + M)
bool kmpSearch(const std::vector<Token>& text, const std::vector<Token>& pattern) {
    if (pattern.empty()) {
        return true;
    }
    if (text.size() < pattern.size()) {
        return false;
    }

    std::vector<int> lps = buildLPS(pattern);
    size_t i = 0;
    size_t j = 0;

    while (i < text.size()) {
        if (text[i] == pattern[j]) {
            ++i;
            ++j;
            if (j == pattern.size()) {
                return true;
            }
        } else if (j != 0) {
            j = static_cast<size_t>(lps[j - 1]);
        } else {
            ++i;
        }
    }
    return false;
}

// Kiem tra S co phai la cay con (subtree) cua T hay khong
bool isSubtree(TreeNode* T, TreeNode* S) {
    if (S == nullptr) {
        return true;
    }
    if (T == nullptr) {
        return false;
    }

    std::vector<Token> serializedT;
    std::vector<Token> serializedS;
    serializePreorder(T, serializedT);
    serializePreorder(S, serializedS);

    return kmpSearch(serializedT, serializedS);
}

int main() {
    // Test 1: S la cay con hop le cua T
    {
        TreeNode* T = new TreeNode(1);
        T->left = new TreeNode(2);
        T->right = new TreeNode(3);
        T->left->left = new TreeNode(4);
        T->left->right = new TreeNode(5);
        T->right->left = new TreeNode(6);
        T->right->right = new TreeNode(7);

        TreeNode* S = new TreeNode(3);
        S->left = new TreeNode(6);
        S->right = new TreeNode(7);

        bool output = isSubtree(T, S);
        bool expected = true;
        std::cout << "Test 1\nInput: T = [1..7], S = [3, 6, 7]\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
        freeTree(T);
        freeTree(S);
    }

    // Test 2: S khong chua day du con chau cua nut trong T -> false
    {
        TreeNode* T = new TreeNode(1);
        T->left = new TreeNode(2);
        T->right = new TreeNode(3);
        T->left->left = new TreeNode(4);
        T->left->right = new TreeNode(5);

        TreeNode* S = new TreeNode(2);
        S->left = new TreeNode(4);

        bool output = isSubtree(T, S);
        bool expected = false;
        std::cout << "Test 2\nInput: T = [1, 2, 3, 4, 5], S = [2, 4] (missing right child 5)\nOutput: "
                  << (output ? "true" : "false")
                  << "\nExpected: " << (expected ? "true" : "false") << "\n\n";
        assert(output == expected);
        freeTree(T);
        freeTree(S);
    }

    // Test 3: Truong hop bien - khac cau truc trai/phai, S rong, T rong
    {
        TreeNode* T = new TreeNode(1);
        T->left = new TreeNode(2);

        TreeNode* S = new TreeNode(1);
        S->right = new TreeNode(2);

        bool outMismatch = isSubtree(T, S);
        bool outEmptyS = isSubtree(T, nullptr);
        bool outEmptyT = isSubtree(nullptr, S);

        std::cout << "Test 3\nInput: Structure mismatch (left vs right), S=null, T=null\nOutput: "
                  << (outMismatch ? "true" : "false") << ", "
                  << (outEmptyS ? "true" : "false") << ", "
                  << (outEmptyT ? "true" : "false")
                  << "\nExpected: false, true, false\n\n";

        assert(outMismatch == false);
        assert(outEmptyS == true);
        assert(outEmptyT == false);
        freeTree(T);
        freeTree(S);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

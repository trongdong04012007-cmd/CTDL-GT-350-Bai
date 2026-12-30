#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>

struct Node {
    int val;
    Node* left;
    Node* right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Tra ve gia tri nho nhat trong cay con goc root, dong thoi cap nhat hieu lon nhat (to tien - hau due)
int minInSubtree(const Node* root, int& maxDiff) {
    if (!root) return INT_MAX;

    // Nut la khong co hau due nao, tra ve chinh gia tri cua no
    if (!root->left && !root->right) {
        return root->val;
    }

    int minLeft = minInSubtree(root->left, maxDiff);
    int minRight = minInSubtree(root->right, maxDiff);
    int minDescendant = std::min(minLeft, minRight);

    // Cap nhat hieu lon nhat giua nut hien tai va hau due nho nhat cua no
    maxDiff = std::max(maxDiff, root->val - minDescendant);

    return std::min(root->val, minDescendant);
}

// Tim hieu lon nhat (node->val - descendant->val) giua mot nut va hau due cua no
// Tra ve INT_MIN neu cay co it hon 2 nut (khong co cap to tien - hau due nao)
int maxDiffAncestorDescendant(const Node* root) {
    if (!root || (!root->left && !root->right)) {
        return INT_MIN;
    }
    int maxDiff = INT_MIN;
    minInSubtree(root, maxDiff);
    return maxDiff;
}

int main() {
    // Test 1: Cay chuan voi hieu lon nhat dat duoc o cap noi bo (8 - 1 = 7)
    //        6
    //       / \
    //      3   8
    //         / \
    //        2   4
    //       / \
    //      1   7
    {
        Node* root = new Node(6);
        root->left = new Node(3);
        root->right = new Node(8);
        root->right->left = new Node(2);
        root->right->right = new Node(4);
        root->right->left->left = new Node(1);
        root->right->left->right = new Node(7);

        int out = maxDiffAncestorDescendant(root);
        int expected = 7;

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree [6, 3, 8, null, null, 2, 4, 1, 7]\n";
        std::cout << "  Output: " << out << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(out == expected);

        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut (khong co cap to tien - hau due)
    {
        int emptyOut = maxDiffAncestorDescendant(nullptr);
        assert(emptyOut == INT_MIN);

        Node* single = new Node(15);
        int singleOut = maxDiffAncestorDescendant(single);
        assert(singleOut == INT_MIN);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [15]\n";
        std::cout << "  Output: Empty=INT_MIN, Single=INT_MIN\n";
        std::cout << "  Expected: Empty=INT_MIN, Single=INT_MIN\n";

        freeTree(single);
    }

    // Test 3: Cay tang dan nghiem ngat (hieu toi da la so am) va cay chua gia tri am
    {
        Node* inc = new Node(1);
        inc->left = new Node(2);
        inc->left->right = new Node(5);

        int incOut = maxDiffAncestorDescendant(inc);
        int incExpected = -1; // max(1-2, 1-5, 2-5) = -1
        assert(incOut == incExpected);

        Node* neg = new Node(5);
        neg->left = new Node(-10);
        neg->right = new Node(3);
        neg->right->left = new Node(-20);

        int negOut = maxDiffAncestorDescendant(neg);
        int negExpected = 25; // 5 - (-20) = 25
        assert(negOut == negExpected);

        std::cout << "Test 3:\n";
        std::cout << "  Input: Increasing tree [1->2->5] and tree with negative values [5, -10, 3, -20]\n";
        std::cout << "  Output: Increasing=" << incOut << ", Negative=" << negOut << "\n";
        std::cout << "  Expected: Increasing=" << incExpected << ", Negative=" << negExpected << "\n";

        freeTree(inc);
        freeTree(neg);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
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

// Ham de quy Post-order kiem tra cay con tai root co dong nhat gia tri khong
bool isUnivalSubtree(const Node* root, int& count) {
    if (!root) return true;

    // Luon duyet ca hai nhanh truoc de khong bo sot cay con ben phai do short-circuit
    bool leftUnival = isUnivalSubtree(root->left, count);
    bool rightUnival = isUnivalSubtree(root->right, count);

    if (!leftUnival || !rightUnival) return false;
    if (root->left && root->left->val != root->val) return false;
    if (root->right && root->right->val != root->val) return false;

    ++count;
    return true;
}

// Dem tong so cay con ma tat ca cac nut trong cay con do co cung gia tri
int countUnivalSubtrees(const Node* root) {
    int count = 0;
    isUnivalSubtree(root, count);
    return count;
}

int main() {
    // Test 1: Cay chuan gom 4 cay con dong gia tri
    //       5
    //      / \
    //     1   5
    //    / \   \
    //   5   5   5
    {
        Node* root = new Node(5);
        root->left = new Node(1);
        root->right = new Node(5);
        root->left->left = new Node(5);
        root->left->right = new Node(5);
        root->right->right = new Node(5);

        int out = countUnivalSubtrees(root);
        int expected = 4;

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree [5, 1, 5, 5, 5, null, 5]\n";
        std::cout << "  Output: " << out << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(out == expected);

        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        int emptyOut = countUnivalSubtrees(nullptr);
        assert(emptyOut == 0);

        Node* single = new Node(9);
        int singleOut = countUnivalSubtrees(single);
        assert(singleOut == 1);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [9]\n";
        std::cout << "  Output: Empty=" << emptyOut << ", Single=" << singleOut << "\n";
        std::cout << "  Expected: Empty=0, Single=1\n";

        freeTree(single);
    }

    // Test 3: Cay co tat ca cac nut giong nhau (gia tri am) va cay toan gia tri khac nhau
    {
        Node* allSame = new Node(-3);
        allSame->left = new Node(-3);
        allSame->right = new Node(-3);
        allSame->left->left = new Node(-3);
        allSame->left->right = new Node(-3);

        int sameOut = countUnivalSubtrees(allSame);
        assert(sameOut == 5);

        Node* allDiff = new Node(1);
        allDiff->left = new Node(2);
        allDiff->right = new Node(3);
        allDiff->left->left = new Node(4);

        int diffOut = countUnivalSubtrees(allDiff);
        assert(diffOut == 2); // Chi 2 nut la: 4 va 3

        std::cout << "Test 3:\n";
        std::cout << "  Input: All-equal 5-node tree [-3] and all-distinct 4-node tree [1,2,3,4]\n";
        std::cout << "  Output: AllEqual=" << sameOut << ", AllDistinct=" << diffOut << "\n";
        std::cout << "  Expected: AllEqual=5, AllDistinct=2\n";

        freeTree(allSame);
        freeTree(allDiff);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

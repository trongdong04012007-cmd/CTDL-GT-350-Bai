#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>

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

// Tim chieu rong lon nhat cua cay nhi phan (so nut toi da tren cung mot muc)
int maxWidth(const Node* root) {
    if (!root) return 0;

    std::queue<const Node*> q;
    q.push(root);
    int best = 0;

    while (!q.empty()) {
        int levelWidth = static_cast<int>(q.size());
        best = std::max(best, levelWidth);

        // Duyet toan bo cac nut o muc hien tai de sinh muc ke tiep
        for (int i = 0; i < levelWidth; ++i) {
            const Node* curr = q.front();
            q.pop();
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
    }
    return best;
}

int main() {
    // Test 1: Cay nhi phan co muc rong nhat o giua (level 2 co 3 nut, level 3 co 1 nut)
    //        1
    //      /   \
    //     2     3
    //    / \     \
    //   4   5     6
    //      /
    //     7
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->right = new Node(6);
        root->left->right->left = new Node(7);

        int out = maxWidth(root);
        int expected = 3;

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree with level widths [1, 2, 3, 1]\n";
        std::cout << "  Output: " << out << "\n";
        std::cout << "  Expected: " << expected << "\n";
        assert(out == expected);

        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        int emptyOut = maxWidth(nullptr);
        assert(emptyOut == 0);

        Node* single = new Node(99);
        int singleOut = maxWidth(single);
        assert(singleOut == 1);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [99]\n";
        std::cout << "  Output: Empty=" << emptyOut << ", Single=" << singleOut << "\n";
        std::cout << "  Expected: Empty=0, Single=1\n";

        freeTree(single);
    }

    // Test 3: Cay day du 3 muc (chieu rong = 4) va cay lech (chieu rong = 1)
    {
        Node* full = new Node(1);
        full->left = new Node(2);
        full->right = new Node(3);
        full->left->left = new Node(4);
        full->left->right = new Node(5);
        full->right->left = new Node(6);
        full->right->right = new Node(7);

        int fullOut = maxWidth(full);
        assert(fullOut == 4);

        Node* skewed = new Node(1);
        skewed->right = new Node(2);
        skewed->right->left = new Node(3);
        skewed->right->left->right = new Node(4);

        int skewedOut = maxWidth(skewed);
        assert(skewedOut == 1);

        std::cout << "Test 3:\n";
        std::cout << "  Input: Full 7-node tree and zig-zag skewed 4-node tree\n";
        std::cout << "  Output: Full=" << fullOut << ", Skewed=" << skewedOut << "\n";
        std::cout << "  Expected: Full=4, Skewed=1\n";

        freeTree(full);
        freeTree(skewed);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

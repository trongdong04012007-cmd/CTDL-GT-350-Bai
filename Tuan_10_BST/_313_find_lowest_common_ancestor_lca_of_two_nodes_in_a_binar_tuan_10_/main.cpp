#include <iostream>
#include <vector>
#include <cassert>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

Node* insertBST(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }
    if (key < root->data) {
        root->left = insertBST(root->left, key);
    } else if (key > root->data) {
        root->right = insertBST(root->right, key);
    }
    return root;
}

Node* buildBST(const std::vector<int>& keys) {
    Node* root = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        root = insertBST(root, keys[i]);
    }
    return root;
}

void freeBST(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

bool contains(Node* root, int key) {
    Node* curr = root;
    while (curr != nullptr) {
        if (key == curr->data) {
            return true;
        }
        curr = (key < curr->data) ? curr->left : curr->right;
    }
    return false;
}

// Tim Lowest Common Ancestor (LCA) cua n1 va n2 trong BST
// Do phuc tap: O(h) thoi gian, O(1) khong gian
Node* findLCA(Node* root, int n1, int n2) {
    // Dam bao ca hai khoa deu ton tai trong BST
    if (!contains(root, n1) || !contains(root, n2)) {
        return nullptr;
    }

    Node* curr = root;
    while (curr != nullptr) {
        if (n1 < curr->data && n2 < curr->data) {
            curr = curr->left;
        } else if (n1 > curr->data && n2 > curr->data) {
            curr = curr->right;
        } else {
            // Diem chia nhanh hoac mot trong hai khoa chinh la curr
            return curr;
        }
    }
    return nullptr;
}

void printLCATest(const char* name, Node* root, int n1, int n2, int expectedVal, bool expectedFound) {
    Node* res = findLCA(root, n1, n2);
    std::cout << name << " - Input: (" << n1 << ", " << n2 << ") | Output: ";
    if (res != nullptr) {
        std::cout << res->data;
    } else {
        std::cout << "NULL";
    }
    std::cout << " | Expected: ";
    if (expectedFound) {
        std::cout << expectedVal << "\n";
        assert(res != nullptr && res->data == expectedVal);
    } else {
        std::cout << "NULL\n";
        assert(res == nullptr);
    }
}

int main() {
    // Test 1: BST chuan voi nhieu cap nut khac nhau
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        Node* root = buildBST(keys);

        printLCATest("Test 1a", root, 8, 12, 10, true);
        printLCATest("Test 1b", root, 8, 25, 15, true);
        printLCATest("Test 1c (Ancestor)", root, 10, 12, 10, true);

        freeBST(root);
    }

    // Test 2: Truong hop bien (cay rong, cay 1 nut, nut khong ton tai)
    {
        Node* emptyRoot = nullptr;
        printLCATest("Test 2a (Empty)", emptyRoot, 1, 2, 0, false);

        Node* singleRoot = buildBST(std::vector<int>{5});
        printLCATest("Test 2b (Single)", singleRoot, 5, 5, 5, true);
        printLCATest("Test 2c (Missing key)", singleRoot, 5, 99, 0, false);
        freeBST(singleRoot);
    }

    // Test 3: BST chua cac khoa am
    {
        std::vector<int> keys = {-20, -30, -10, -15, -5};
        Node* root = buildBST(keys);

        printLCATest("Test 3a (Negatives)", root, -15, -5, -10, true);
        printLCATest("Test 3b (Negatives root)", root, -30, -5, -20, true);

        freeBST(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

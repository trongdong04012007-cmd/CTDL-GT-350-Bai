#include <iostream>
#include <vector>
#include <cassert>

// Cau truc nut BST
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

Node* insertBST(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->data) {
        root->left = insertBST(root->left, key);
    } else if (key > root->data) {
        root->right = insertBST(root->right, key);
    }
    return root;
}

// Tim kiem khoa trong BST (cai dat vong lap voi do phuc tap khong gian O(1))
const Node* searchBST(const Node* root, int key) {
    const Node* curr = root;
    while (curr != nullptr) {
        if (key == curr->data) {
            return curr;
        }
        if (key < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return nullptr;
}

void runTest(int testId, const Node* root, int key, bool expectedFound) {
    const Node* found = searchBST(root, key);
    bool actualFound = (found != nullptr);

    std::cout << "Test " << testId << ":\n";
    std::cout << "  Search key: " << key << "\n";
    std::cout << "  Output:     " << (actualFound ? "Found" : "Not found") << "\n";
    std::cout << "  Expected:   " << (expectedFound ? "Found" : "Not found") << "\n\n";

    assert(actualFound == expectedFound);
    if (actualFound) {
        assert(found->data == key);
    }
}

int main() {
    int keys[] = {15, 10, 20, 8, 12, 16, 25, -5};
    Node* root = nullptr;
    for (int i = 0; i < 8; ++i) {
        root = insertBST(root, keys[i]);
    }

    // Test 1: Tim thay nut goc va nut la
    runTest(1, root, 15, true);
    runTest(2, root, -5, true);

    // Test 3: Tim thay nut trung gian
    runTest(3, root, 12, true);

    // Test 4: Khoa khong ton tai (nho hon min, o giua, lon hon max)
    runTest(4, root, 18, false);
    runTest(5, root, 100, false);

    // Test 6: Tim kiem tren cay rong
    runTest(6, nullptr, 10, false);

    deleteTree(root);
    std::cout << "All tests passed!" << std::endl;
    return 0;
}

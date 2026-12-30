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

void freeBST(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

Node* findMaximum(Node* root) {
    while (root != nullptr && root->right != nullptr) {
        root = root->right;
    }
    return root;
}

// Tim nut tien nhiem inorder (gia tri lon nhat nho hon key) trong BST
// Do phuc tap: O(h) thoi gian, O(1) khong gian
Node* findInorderPredecessor(Node* root, int key) {
    Node* prec = nullptr;
    Node* curr = root;

    while (curr != nullptr) {
        if (key == curr->data) {
            // Neu co cay con trai, tien nhiem la phan tu lon nhat cua cay con trai
            if (curr->left != nullptr) {
                return findMaximum(curr->left);
            }
            break;
        } else if (key < curr->data) {
            curr = curr->left;
        } else {
            // Re phai: nut hien tai la ung cu vien tien nhiem gan nhat
            prec = curr;
            curr = curr->right;
        }
    }
    return prec;
}

Node* buildBST(const std::vector<int>& keys) {
    Node* root = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        root = insertBST(root, keys[i]);
    }
    return root;
}

void printResult(const char* name, int key, Node* res, int expectedVal, bool expectedFound) {
    std::cout << name << " - Key: " << key << " | Output: ";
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
    // Test 1: BST chuan voi cac truong hop co cay con trai, khong co cay con trai, va nho nhat
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        Node* root = buildBST(keys);

        printResult("Test 1a", 15, findInorderPredecessor(root, 15), 12, true);
        printResult("Test 1b", 10, findInorderPredecessor(root, 10), 8, true);
        printResult("Test 1c", 16, findInorderPredecessor(root, 16), 15, true);
        printResult("Test 1d", 8, findInorderPredecessor(root, 8), 0, false);

        freeBST(root);
    }

    // Test 2: Truong hop bien: cay rong va cay 1 nut
    {
        Node* emptyRoot = nullptr;
        printResult("Test 2a (Empty)", 10, findInorderPredecessor(emptyRoot, 10), 0, false);

        Node* singleRoot = buildBST(std::vector<int>{42});
        printResult("Test 2b (Single)", 42, findInorderPredecessor(singleRoot, 42), 0, false);
        freeBST(singleRoot);
    }

    // Test 3: BST chua khoa am va khoa khong ton tai (tra ve gia tri lon nhat < key)
    {
        std::vector<int> keys = {-10, -20, -5, -15, -3};
        Node* root = buildBST(keys);

        printResult("Test 3a", -15, findInorderPredecessor(root, -15), -20, true);
        printResult("Test 3b", -3, findInorderPredecessor(root, -3), -5, true);
        printResult("Test 3c (Not in BST)", -4, findInorderPredecessor(root, -4), -5, true);

        freeBST(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

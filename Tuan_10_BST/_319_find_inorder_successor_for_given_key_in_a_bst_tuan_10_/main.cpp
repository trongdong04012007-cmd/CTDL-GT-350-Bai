#include <cassert>
#include <iostream>
#include <vector>

// Cau truc mot nut trong Cay Nhi Phan Tim Kiem (BST)
struct Node {
    int val;
    Node* left;
    Node* right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Chen mot gia tri vao BST
Node* insertBST(Node* root, int val) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->val) {
        root->left = insertBST(root->left, val);
    } else if (val > root->val) {
        root->right = insertBST(root->right, val);
    }
    return root;
}

// Giai phong bo nho toan bo BST
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Tim nut co gia tri nho nhat trong cay con
Node* findMin(Node* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

// Tim Inorder Successor (nut ke tiep theo thu tu duyet giua) cua khoa key trong BST.
// Tra ve nullptr neu khong ton tai nut nao lon hon key.
Node* findInorderSuccessor(Node* root, int key) {
    Node* successor = nullptr;
    Node* curr = root;

    while (curr != nullptr) {
        if (key < curr->val) {
            // curr la ung cu vien cho successor, tiep tuc tim ben trai xem co gia tri nho hon nhung van > key
            successor = curr;
            curr = curr->left;
        } else if (key > curr->val) {
            curr = curr->right;
        } else {
            // Tim thay nut co gia tri bang key:
            // Neu co cay con phai, successor la nut nho nhat ben phai
            if (curr->right != nullptr) {
                successor = findMin(curr->right);
            }
            break;
        }
    }
    return successor;
}

Node* buildBST(const std::vector<int>& values) {
    Node* root = nullptr;
    for (size_t i = 0; i < values.size(); ++i) {
        root = insertBST(root, values[i]);
    }
    return root;
}

void printResult(const char* testName, int key, Node* res, bool hasExpected, int expectedVal) {
    std::cout << testName << " | Key = " << key << " | Output = ";
    if (res != nullptr) {
        std::cout << res->val;
    } else {
        std::cout << "NULL";
    }
    std::cout << " | Expected = ";
    if (hasExpected) {
        std::cout << expectedVal;
    } else {
        std::cout << "NULL";
    }
    std::cout << "\n";
}

int main() {
    // Test 1: BST chuan voi cac truong hop co cay con phai, to tien, va phan tu lon nhat
    std::vector<int> vals1 = {15, 10, 20, 8, 12, 16, 25};
    Node* root1 = buildBST(vals1);

    Node* r1a = findInorderSuccessor(root1, 10); // Co cay con phai -> 12
    printResult("Test 1a", 10, r1a, true, 12);
    assert(r1a != nullptr && r1a->val == 12);

    Node* r1b = findInorderSuccessor(root1, 12); // Khong co cay con phai -> to tien 15
    printResult("Test 1b", 12, r1b, true, 15);
    assert(r1b != nullptr && r1b->val == 15);

    Node* r1c = findInorderSuccessor(root1, 25); // Lon nhat -> NULL
    printResult("Test 1c", 25, r1c, false, 0);
    assert(r1c == nullptr);

    Node* r1d = findInorderSuccessor(root1, 14); // Khoa khong co trong BST -> 15
    printResult("Test 1d", 14, r1d, true, 15);
    assert(r1d != nullptr && r1d->val == 15);
    freeTree(root1);

    // Test 2: Truong hop bien - Cay rong va cay chi co 1 nut
    Node* emptyRoot = nullptr;
    Node* r2a = findInorderSuccessor(emptyRoot, 10);
    printResult("Test 2a (empty)", 10, r2a, false, 0);
    assert(r2a == nullptr);

    Node* singleRoot = buildBST(std::vector<int>{42});
    Node* r2b = findInorderSuccessor(singleRoot, 42);
    printResult("Test 2b (single)", 42, r2b, false, 0);
    assert(r2b == nullptr);
    freeTree(singleRoot);

    // Test 3: BST lech va chua gia tri am
    std::vector<int> vals3 = {-10, -20, -5, -15, -3};
    Node* root3 = buildBST(vals3);
    Node* r3a = findInorderSuccessor(root3, -15);
    printResult("Test 3a (negative)", -15, r3a, true, -10);
    assert(r3a != nullptr && r3a->val == -10);

    Node* r3b = findInorderSuccessor(root3, -5);
    printResult("Test 3b (negative)", -5, r3b, true, -3);
    assert(r3b != nullptr && r3b->val == -3);
    freeTree(root3);

    std::cout << "All tests passed!\n";
    return 0;
}

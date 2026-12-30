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

struct FloorCeil {
    bool hasFloor;
    int floorVal;
    bool hasCeil;
    int ceilVal;
};

// Tim dong thoi Floor (<= key lon nhat) va Ceil (>= key nho nhat) trong 1 lan duyet BST
// Do phuc tap: O(h) thoi gian, O(1) khong gian
FloorCeil findFloorAndCeil(Node* root, int key) {
    FloorCeil res = {false, 0, false, 0};
    Node* curr = root;

    while (curr != nullptr) {
        if (curr->data == key) {
            res.hasFloor = true;
            res.floorVal = curr->data;
            res.hasCeil = true;
            res.ceilVal = curr->data;
            return res;
        } else if (key < curr->data) {
            // curr->data > key -> ung cu vien cho Ceil
            res.hasCeil = true;
            res.ceilVal = curr->data;
            curr = curr->left;
        } else {
            // curr->data < key -> ung cu vien cho Floor
            res.hasFloor = true;
            res.floorVal = curr->data;
            curr = curr->right;
        }
    }
    return res;
}

void runTest(const char* name, Node* root, int key,
             bool expHasFloor, int expFloor,
             bool expHasCeil, int expCeil) {
    FloorCeil out = findFloorAndCeil(root, key);
    std::cout << name << " - Key: " << key << " | Output: (Floor=";
    if (out.hasFloor) std::cout << out.floorVal; else std::cout << "NONE";
    std::cout << ", Ceil=";
    if (out.hasCeil) std::cout << out.ceilVal; else std::cout << "NONE";
    std::cout << ") | Expected: (Floor=";
    if (expHasFloor) std::cout << expFloor; else std::cout << "NONE";
    std::cout << ", Ceil=";
    if (expHasCeil) std::cout << expCeil; else std::cout << "NONE";
    std::cout << ")\n";

    assert(out.hasFloor == expHasFloor);
    if (expHasFloor) assert(out.floorVal == expFloor);
    assert(out.hasCeil == expHasCeil);
    if (expHasCeil) assert(out.ceilVal == expCeil);
}

int main() {
    // Test 1: BST chuan voi gia tri nam giua, trung khop, nho hon min va lon hon max
    {
        std::vector<int> keys = {8, 4, 12, 2, 6, 10, 14};
        Node* root = buildBST(keys);

        runTest("Test 1a", root, 5, true, 4, true, 6);
        runTest("Test 1b (Exact)", root, 8, true, 8, true, 8);
        runTest("Test 1c (Below min)", root, 1, false, 0, true, 2);
        runTest("Test 1d (Above max)", root, 15, true, 14, false, 0);

        freeBST(root);
    }

    // Test 2: Truong hop bien (cay rong, cay 1 nut)
    {
        Node* emptyRoot = nullptr;
        runTest("Test 2a (Empty)", emptyRoot, 10, false, 0, false, 0);

        Node* singleRoot = buildBST(std::vector<int>{10});
        runTest("Test 2b (Single <)", singleRoot, 5, false, 0, true, 10);
        runTest("Test 2c (Single ==)", singleRoot, 10, true, 10, true, 10);
        runTest("Test 2d (Single >)", singleRoot, 15, true, 10, false, 0);
        freeBST(singleRoot);
    }

    // Test 3: BST chua cac khoa am
    {
        std::vector<int> keys = {-10, -20, -5, -15, 0};
        Node* root = buildBST(keys);

        runTest("Test 3a (Negatives)", root, -12, true, -15, true, -10);
        runTest("Test 3b (Negatives)", root, -3, true, -5, true, 0);

        freeBST(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

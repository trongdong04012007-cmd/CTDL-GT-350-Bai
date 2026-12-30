#include <cassert>
#include <iostream>
#include <queue>

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void deleteTree(Node* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Tim nut ke tiep ben phai trong cung mot tang voi nut co gia tri targetVal.
// Tra ve nullptr neu khong tim thay hoac nut do la nut phai nhat cua tang.
Node* findRightNode(Node* root, int targetVal) {
    if (root == nullptr) return nullptr;

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = (int)q.size();
        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();

            if (curr->val == targetVal) {
                // Neu khong phai nut cuoi cung cua tang hien tai thi phan tu dau hang doi chinh la nut ben phai ke tiep
                if (i + 1 < sz) {
                    return q.front();
                }
                return nullptr;
            }

            if (curr->left != nullptr) q.push(curr->left);
            if (curr->right != nullptr) q.push(curr->right);
        }
    }

    return nullptr;
}

int main() {
    // Test 1: Nut ke tiep la anh em ho (cousin), khong phai anh em ruot
    //         1
    //       /   \
    //      2     3
    //     /       \
    //    4         6
    //   /         /
    //  7         8
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->right->right = new Node(6);
    t1->left->left->left = new Node(7);
    t1->right->right->left = new Node(8);

    Node* r1a = findRightNode(t1, 4);
    std::cout << "Test 1a | Input: Tree [1,2,3,4,null,null,6,7,null,8], target=4 | Output: "
              << (r1a ? r1a->val : -1) << " | Expected: 6\n";
    assert(r1a != nullptr && r1a->val == 6);

    Node* r1b = findRightNode(t1, 7);
    std::cout << "Test 1b | Input: Same tree, target=7 | Output: "
              << (r1b ? r1b->val : -1) << " | Expected: 8\n";
    assert(r1b != nullptr && r1b->val == 8);

    Node* r1c = findRightNode(t1, 6);
    std::cout << "Test 1c | Input: Same tree, target=6 (rightmost) | Output: "
              << (r1c == nullptr ? "nullptr" : "node") << " | Expected: nullptr\n";
    assert(r1c == nullptr);
    deleteTree(t1);

    // Test 2: Cay rong, cay 1 nut (goc), va gia tri khong ton tai
    Node* r2a = findRightNode(nullptr, 10);
    std::cout << "Test 2a | Input: Empty tree [], target=10 | Output: "
              << (r2a == nullptr ? "nullptr" : "node") << " | Expected: nullptr\n";
    assert(r2a == nullptr);

    Node* t2Single = new Node(10);
    Node* r2b = findRightNode(t2Single, 10);
    std::cout << "Test 2b | Input: Single node [10], target=10 | Output: "
              << (r2b == nullptr ? "nullptr" : "node") << " | Expected: nullptr\n";
    assert(r2b == nullptr);

    Node* r2c = findRightNode(t2Single, 99);
    std::cout << "Test 2c | Input: Single node [10], target=99 (not found) | Output: "
              << (r2c == nullptr ? "nullptr" : "node") << " | Expected: nullptr\n";
    assert(r2c == nullptr);
    deleteTree(t2Single);

    // Test 3: Cay co gia tri am va anh em ruot lien ke
    //       0
    //     /   \
    //   -5     -2
    //   / \
    // -9  -1
    Node* t3 = new Node(0);
    t3->left = new Node(-5);
    t3->right = new Node(-2);
    t3->left->left = new Node(-9);
    t3->left->right = new Node(-1);

    Node* r3 = findRightNode(t3, -9);
    std::cout << "Test 3 | Input: Tree [0,-5,-2,-9,-1], target=-9 | Output: "
              << (r3 ? r3->val : 0) << " | Expected: -1\n";
    assert(r3 != nullptr && r3->val == -1);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

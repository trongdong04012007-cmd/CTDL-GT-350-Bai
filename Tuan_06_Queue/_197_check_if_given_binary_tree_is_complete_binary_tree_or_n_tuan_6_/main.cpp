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

// Kiem tra cay nhi phan co phai la Complete Binary Tree hay khong
bool isCompleteBinaryTree(Node* root) {
    if (root == nullptr) return true;

    std::queue<Node*> q;
    q.push(root);
    bool seenNull = false;

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        if (curr == nullptr) {
            // Khi da gap nut nullptr thi khong duoc phep gap nut khac nullptr nao nua
            seenNull = true;
        } else {
            if (seenNull) {
                return false;
            }
            q.push(curr->left);
            q.push(curr->right);
        }
    }

    return true;
}

int main() {
    // Test 1: Cay nhi phan day du (Complete) co 5 nut
    //        1
    //      /   \
    //     2     3
    //    / \
    //   4   5
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->left->right = new Node(5);

    bool out1 = isCompleteBinaryTree(t1);
    std::cout << "Test 1 | Input: Complete tree [1,2,3,4,5] | Output: "
              << (out1 ? "true" : "false") << " | Expected: true\n";
    assert(out1 == true);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut (deu la Complete)
    bool out2a = isCompleteBinaryTree(nullptr);
    std::cout << "Test 2a | Input: Empty tree [] | Output: "
              << (out2a ? "true" : "false") << " | Expected: true\n";
    assert(out2a == true);

    Node* t2Single = new Node(10);
    bool out2b = isCompleteBinaryTree(t2Single);
    std::cout << "Test 2b | Input: Single node [10] | Output: "
              << (out2b ? "true" : "false") << " | Expected: true\n";
    assert(out2b == true);
    deleteTree(t2Single);

    // Test 3: Cay khong phai Complete (nut 3 chi co con phai, hoac nut 2 thieu con phai nhung nut 3 co con)
    //        1
    //      /   \
    //     2     3
    //    /     /
    //   4     6
    Node* t3 = new Node(1);
    t3->left = new Node(2);
    t3->right = new Node(3);
    t3->left->left = new Node(4);
    t3->right->left = new Node(6);

    bool out3 = isCompleteBinaryTree(t3);
    std::cout << "Test 3 | Input: Non-complete tree [1,2,3,4,null,6] | Output: "
              << (out3 ? "true" : "false") << " | Expected: false\n";
    assert(out3 == false);
    deleteTree(t3);

    // Test 4: Nut goc chi co con phai (khong phai Complete)
    //    1
    //     \
    //      2
    Node* t4 = new Node(1);
    t4->right = new Node(2);
    bool out4 = isCompleteBinaryTree(t4);
    std::cout << "Test 4 | Input: Missing left child [1,null,2] | Output: "
              << (out4 ? "true" : "false") << " | Expected: false\n";
    assert(out4 == false);
    deleteTree(t4);

    std::cout << "All tests passed!\n";
    return 0;
}

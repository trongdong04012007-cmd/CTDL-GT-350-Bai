#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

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

// Lay cac nut goc (trai nhat va phai nhat) cua tung tang trong cay nhi phan.
// Neu tang chi co 1 nut thi chi lay 1 lan.
std::vector<int> cornerNodesPerLevel(Node* root) {
    std::vector<int> result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = (int)q.size();
        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();

            // Chi lay nut dau (i == 0) va nut cuoi (i == sz - 1) cua moi tang
            if (i == 0 || i == sz - 1) {
                result.push_back(curr->val);
            }

            if (curr->left != nullptr) q.push(curr->left);
            if (curr->right != nullptr) q.push(curr->right);
        }
    }

    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan day du 3 tang
    //         1
    //       /   \
    //      2     3
    //     / \   / \
    //    4   5 6   7
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->left->right = new Node(5);
    t1->right->left = new Node(6);
    t1->right->right = new Node(7);

    std::vector<int> out1 = cornerNodesPerLevel(t1);
    std::vector<int> exp1 = {1, 2, 3, 4, 7};
    std::cout << "Test 1 | Input: Full tree [1,2,3,4,5,6,7] | Output: ";
    printVector(out1);
    std::cout << " | Expected: ";
    printVector(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    std::vector<int> out2a = cornerNodesPerLevel(nullptr);
    std::vector<int> exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printVector(out2a);
    std::cout << " | Expected: ";
    printVector(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(88);
    std::vector<int> out2b = cornerNodesPerLevel(t2Single);
    std::vector<int> exp2b = {88};
    std::cout << "Test 2b | Input: Single node [88] | Output: ";
    printVector(out2b);
    std::cout << " | Expected: ";
    printVector(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay co tang 1 nut va tang nhieu nut, chua so am
    //         15
    //        /  \
    //      10    20
    //     / \    / \
    //    8  12  16  25
    //   /
    // -3
    Node* t3 = new Node(15);
    t3->left = new Node(10);
    t3->right = new Node(20);
    t3->left->left = new Node(8);
    t3->left->right = new Node(12);
    t3->right->left = new Node(16);
    t3->right->right = new Node(25);
    t3->left->left->left = new Node(-3);

    std::vector<int> out3 = cornerNodesPerLevel(t3);
    std::vector<int> exp3 = {15, 10, 20, 8, 25, -3};
    std::cout << "Test 3 | Input: Tree [15,10,20,8,12,16,25,-3] | Output: ";
    printVector(out3);
    std::cout << " | Expected: ";
    printVector(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

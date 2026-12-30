#include <cassert>
#include <iostream>
#include <queue>
#include <stack>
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

// Duyet cay theo tang tu duoi len (Reverse Level Order), cung tang van tu trai sang phai
std::vector<int> reverseLevelOrder(Node* root) {
    std::vector<int> result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    std::stack<int> st;
    q.push(root);

    // Day con phai truoc, con trai sau vao queue de khi lay ra tu stack se giu dung thu tu trai -> phai
    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();
        st.push(curr->val);

        if (curr->right != nullptr) q.push(curr->right);
        if (curr->left != nullptr) q.push(curr->left);
    }

    while (!st.empty()) {
        result.push_back(st.top());
        st.pop();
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
    //        1
    //      /   \
    //     2     3
    //    / \   / \
    //   4   5 6   7
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->left->right = new Node(5);
    t1->right->left = new Node(6);
    t1->right->right = new Node(7);

    std::vector<int> out1 = reverseLevelOrder(t1);
    std::vector<int> exp1 = {4, 5, 6, 7, 2, 3, 1};
    std::cout << "Test 1 | Input: Full tree [1,2,3,4,5,6,7] | Output: ";
    printVector(out1);
    std::cout << " | Expected: ";
    printVector(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    std::vector<int> out2a = reverseLevelOrder(nullptr);
    std::vector<int> exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printVector(out2a);
    std::cout << " | Expected: ";
    printVector(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(99);
    std::vector<int> out2b = reverseLevelOrder(t2Single);
    std::vector<int> exp2b = {99};
    std::cout << "Test 2b | Input: Single node [99] | Output: ";
    printVector(out2b);
    std::cout << " | Expected: ";
    printVector(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay lech va co gia tri am
    //       10
    //      /  \
    //    -2    7
    //      \
    //       0
    //      /
    //    -5
    Node* t3 = new Node(10);
    t3->left = new Node(-2);
    t3->right = new Node(7);
    t3->left->right = new Node(0);
    t3->left->right->left = new Node(-5);

    std::vector<int> out3 = reverseLevelOrder(t3);
    std::vector<int> exp3 = {-5, 0, -2, 7, 10};
    std::cout << "Test 3 | Input: Skewed/uneven tree [10,-2,7,null,0,-5] | Output: ";
    printVector(out3);
    std::cout << " | Expected: ";
    printVector(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

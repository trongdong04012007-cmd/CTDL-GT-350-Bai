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

// Tim goc nhin ben trai (Left View): nut dau tien o moi tang khi duyet tu trai sang phai
std::vector<int> leftView(Node* root) {
    std::vector<int> result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = (int)q.size();
        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();

            // Nut dau tien cua tang chinh la nut nhin thay tu ben trai
            if (i == 0) {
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
    // Test 1: Cay co nhanh phai sau hon nhanh trai
    //         1
    //       /   \
    //      2     3
    //       \   / \
    //        4 5   6
    //         /
    //        7
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->right = new Node(4);
    t1->right->left = new Node(5);
    t1->right->right = new Node(6);
    t1->right->left->left = new Node(7);

    std::vector<int> out1 = leftView(t1);
    std::vector<int> exp1 = {1, 2, 4, 7};
    std::cout << "Test 1 | Input: Tree [1,2,3,null,4,5,6,null,null,7] | Output: ";
    printVector(out1);
    std::cout << " | Expected: ";
    printVector(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    std::vector<int> out2a = leftView(nullptr);
    std::vector<int> exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printVector(out2a);
    std::cout << " | Expected: ";
    printVector(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(-5);
    std::vector<int> out2b = leftView(t2Single);
    std::vector<int> exp2b = {-5};
    std::cout << "Test 2b | Input: Single node [-5] | Output: ";
    printVector(out2b);
    std::cout << " | Expected: ";
    printVector(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay lech hoan toan ve ben phai (tat ca nut deu thay tu ben trai)
    //   10 -> 20 -> 30 -> 40
    Node* t3 = new Node(10);
    t3->right = new Node(20);
    t3->right->right = new Node(30);
    t3->right->right->right = new Node(40);

    std::vector<int> out3 = leftView(t3);
    std::vector<int> exp3 = {10, 20, 30, 40};
    std::cout << "Test 3 | Input: Right-skewed tree [10,null,20,null,30,null,40] | Output: ";
    printVector(out3);
    std::cout << " | Expected: ";
    printVector(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

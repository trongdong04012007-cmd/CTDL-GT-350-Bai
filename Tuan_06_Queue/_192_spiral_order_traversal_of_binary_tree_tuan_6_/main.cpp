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

// Duyet cay nhi phan theo thu tu xoan oc (Spiral / Zigzag Order):
// Tang 0 (goc): trai -> phai; Tang 1: phai -> trai; xen ke qua tung tang.
std::vector<int> spiralOrderTraversal(Node* root) {
    std::vector<int> result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int sz = (int)q.size();
        std::vector<int> level(sz);

        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();

            // Dat gia tri vao vi tri thuan hoac nghich tuy thuoc huong cua tang
            int idx = leftToRight ? i : (sz - 1 - i);
            level[idx] = curr->val;

            if (curr->left != nullptr) q.push(curr->left);
            if (curr->right != nullptr) q.push(curr->right);
        }

        for (int i = 0; i < sz; ++i) {
            result.push_back(level[i]);
        }
        leftToRight = !leftToRight;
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
    // Test 1: Cay nhi phan day du 3 tang (1..7)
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

    std::vector<int> out1 = spiralOrderTraversal(t1);
    std::vector<int> exp1 = {1, 3, 2, 4, 5, 6, 7};
    std::cout << "Test 1 | Input: Full tree [1,2,3,4,5,6,7] | Output: ";
    printVector(out1);
    std::cout << " | Expected: ";
    printVector(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    Node* t2Empty = nullptr;
    std::vector<int> out2a = spiralOrderTraversal(t2Empty);
    std::vector<int> exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printVector(out2a);
    std::cout << " | Expected: ";
    printVector(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(42);
    std::vector<int> out2b = spiralOrderTraversal(t2Single);
    std::vector<int> exp2b = {42};
    std::cout << "Test 2b | Input: Single node [42] | Output: ";
    printVector(out2b);
    std::cout << " | Expected: ";
    printVector(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay khong can bang voi gia tri am va trung lap
    //       -10
    //       /  \
    //      5    5
    //     /      \
    //   -3        8
    //   /
    //  12
    Node* t3 = new Node(-10);
    t3->left = new Node(5);
    t3->right = new Node(5);
    t3->left->left = new Node(-3);
    t3->right->right = new Node(8);
    t3->left->left->left = new Node(12);

    std::vector<int> out3 = spiralOrderTraversal(t3);
    std::vector<int> exp3 = {-10, 5, 5, -3, 8, 12};
    std::cout << "Test 3 | Input: Unbalanced tree with negatives/duplicates [-10,5,5,-3,null,null,8,12] | Output: ";
    printVector(out3);
    std::cout << " | Expected: ";
    printVector(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

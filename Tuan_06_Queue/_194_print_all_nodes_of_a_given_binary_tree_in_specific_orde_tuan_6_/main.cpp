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

// In cac nut theo thu tu dac biet: tung tang tu tren xuong,
// trong moi tang ghep cap doi xung tu hai ben ngoai vao trong (trai nhat, phai nhat, ...)
std::vector<int> printSpecificOrder(Node* root) {
    std::vector<int> result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = (int)q.size();
        std::vector<int> level;
        level.reserve(sz);

        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();
            level.push_back(curr->val);

            if (curr->left != nullptr) q.push(curr->left);
            if (curr->right != nullptr) q.push(curr->right);
        }

        // Ghep cap tu ngoai vao trong bang hai con tro l va r
        int l = 0;
        int r = sz - 1;
        while (l <= r) {
            result.push_back(level[l]);
            if (l < r) {
                result.push_back(level[r]);
            }
            ++l;
            --r;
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
    // Test 1: Cay nhi phan hoan hao 4 tang (1..15)
    //             1
    //         /       \
    //        2         3
    //      /   \     /   \
    //     4     5   6     7
    //    / \   / \ / \   / \
    //   8  9 10 11 12 13 14 15
    std::vector<Node*> nodes(16, nullptr);
    for (int i = 1; i <= 15; ++i) {
        nodes[i] = new Node(i);
    }
    for (int i = 1; i <= 7; ++i) {
        nodes[i]->left = nodes[2 * i];
        nodes[i]->right = nodes[2 * i + 1];
    }

    std::vector<int> out1 = printSpecificOrder(nodes[1]);
    std::vector<int> exp1 = {1, 2, 3, 4, 7, 5, 6, 8, 15, 9, 14, 10, 13, 11, 12};
    std::cout << "Test 1 | Input: Perfect tree (1..15) | Output: ";
    printVector(out1);
    std::cout << " | Expected: ";
    printVector(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(nodes[1]);

    // Test 2: Cay rong va cay 1 nut
    std::vector<int> out2a = printSpecificOrder(nullptr);
    std::vector<int> exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printVector(out2a);
    std::cout << " | Expected: ";
    printVector(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(7);
    std::vector<int> out2b = printSpecificOrder(t2Single);
    std::vector<int> exp2b = {7};
    std::cout << "Test 2b | Input: Single node [7] | Output: ";
    printVector(out2b);
    std::cout << " | Expected: ";
    printVector(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay khong hoan hao (tang le nut va gia tri am)
    //        -1
    //       /  \
    //      2    3
    //     / \    \
    //    4   5    6
    Node* t3 = new Node(-1);
    t3->left = new Node(2);
    t3->right = new Node(3);
    t3->left->left = new Node(4);
    t3->left->right = new Node(5);
    t3->right->right = new Node(6);

    std::vector<int> out3 = printSpecificOrder(t3);
    std::vector<int> exp3 = {-1, 2, 3, 4, 6, 5};
    std::cout << "Test 3 | Input: Incomplete tree [-1,2,3,4,5,null,6] | Output: ";
    printVector(out3);
    std::cout << " | Expected: ";
    printVector(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

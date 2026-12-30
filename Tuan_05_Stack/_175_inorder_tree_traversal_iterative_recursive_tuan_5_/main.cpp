#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

// Cau truc mot node trong cay nhi phan
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

// Cach 1: Duyet trung thu tu (Inorder: Trai - Goc - Phai) bang de quy
void inorderRecursiveHelper(const Node* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    inorderRecursiveHelper(root->left, out);
    out.push_back(root->data);
    inorderRecursiveHelper(root->right, out);
}

std::vector<int> inorderRecursive(const Node* root) {
    std::vector<int> out;
    inorderRecursiveHelper(root, out);
    return out;
}

// Cach 2: Duyet trung thu tu (Inorder) khu de quy bang Stack
std::vector<int> inorderIterative(const Node* root) {
    std::vector<int> out;
    std::stack<const Node*> st;
    const Node* curr = root;

    while (!st.empty() || curr != nullptr) {
        if (curr != nullptr) {
            // Di sau xuong nhanh ben trai va luu duong di vao stack
            st.push(curr);
            curr = curr->left;
        } else {
            // Khong con nhanh trai -> tham node o dinh stack roi sang phai
            curr = st.top();
            st.pop();
            out.push_back(curr->data);
            curr = curr->right;
        }
    }

    return out;
}

void runTest(int testId,
             const std::string& desc,
             const Node* root,
             const std::vector<int>& expected) {
    std::vector<int> outRec = inorderRecursive(root);
    std::vector<int> outIter = inorderIterative(root);

    std::cout << "Test " << testId << " (" << desc << ")\n";
    std::cout << "  Output (Recursive): ";
    printVector(outRec);
    std::cout << "\n  Output (Iterative): ";
    printVector(outIter);
    std::cout << "\n  Expected          : ";
    printVector(expected);
    std::cout << "\n";

    assert(outRec == expected);
    assert(outIter == expected);
}

int main() {
    /* Test 1: Cay nhi phan tong quat
               1
             /   \
            2     3
           /     / \
          4     5   6
               / \
              7   8
       Inorder: [4, 2, 1, 7, 5, 8, 3, 6]
    */
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->right->left = new Node(5);
    t1->right->right = new Node(6);
    t1->right->left->left = new Node(7);
    t1->right->left->right = new Node(8);
    runTest(1, "General binary tree", t1, {4, 2, 1, 7, 5, 8, 3, 6});

    // Test 2: Cay rong va cay 1 node
    runTest(2, "Empty tree", nullptr, {});
    Node* single = new Node(42);
    runTest(3, "Single node tree", single, {42});

    // Test 3: Cay lech trai hoan toan: 4 -> 3 -> 2 -> 1
    Node* leftSkewed = new Node(4);
    leftSkewed->left = new Node(3);
    leftSkewed->left->left = new Node(2);
    leftSkewed->left->left->left = new Node(1);
    runTest(4, "Left-skewed tree", leftSkewed, {1, 2, 3, 4});

    freeTree(t1);
    freeTree(single);
    freeTree(leftSkewed);

    std::cout << "All tests passed!\n";
    return 0;
}

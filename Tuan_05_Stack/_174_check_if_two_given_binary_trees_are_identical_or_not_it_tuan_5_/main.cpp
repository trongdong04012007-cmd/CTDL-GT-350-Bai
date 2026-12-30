#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <utility>

// Cau truc mot node cua cay nhi phan
struct Node {
    int key;
    Node* left;
    Node* right;
    explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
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

// Cach 1: Kiem tra hai cay giong nhau bang de quy
bool isIdenticalRecursive(const Node* x, const Node* y) {
    // Ca hai cung rong -> giong nhau
    if (x == nullptr && y == nullptr) {
        return true;
    }
    // Mot cay rong, mot cay khong -> khac nhau
    if (x == nullptr || y == nullptr) {
        return false;
    }
    // Gia tri bang nhau va hai cay con trai, phai cung giong nhau
    return (x->key == y->key) &&
           isIdenticalRecursive(x->left, y->left) &&
           isIdenticalRecursive(x->right, y->right);
}

// Cach 2: Kiem tra hai cay giong nhau khu de quy bang Stack
bool isIdenticalIterative(const Node* x, const Node* y) {
    if (x == nullptr && y == nullptr) {
        return true;
    }
    if (x == nullptr || y == nullptr) {
        return false;
    }

    std::stack<std::pair<const Node*, const Node*> > st;
    st.push(std::make_pair(x, y));

    while (!st.empty()) {
        const Node* n1 = st.top().first;
        const Node* n2 = st.top().second;
        st.pop();

        if (n1->key != n2->key) {
            return false;
        }

        // Kiem tra nhanh trai
        if (n1->left != nullptr && n2->left != nullptr) {
            st.push(std::make_pair(n1->left, n2->left));
        } else if (n1->left != nullptr || n2->left != nullptr) {
            return false;
        }

        // Kiem tra nhanh phai
        if (n1->right != nullptr && n2->right != nullptr) {
            st.push(std::make_pair(n1->right, n2->right));
        } else if (n1->right != nullptr || n2->right != nullptr) {
            return false;
        }
    }

    return true;
}

void runTest(int testId,
             const std::string& desc,
             const Node* t1,
             const Node* t2,
             bool expected) {
    bool outRec = isIdenticalRecursive(t1, t2);
    bool outIter = isIdenticalIterative(t1, t2);

    std::cout << "Test " << testId << " (" << desc << ")\n";
    std::cout << "  Output (Recursive): " << (outRec ? "true" : "false") << "\n";
    std::cout << "  Output (Iterative): " << (outIter ? "true" : "false") << "\n";
    std::cout << "  Expected          : " << (expected ? "true" : "false") << "\n";

    assert(outRec == expected);
    assert(outIter == expected);
}

int main() {
    // Test 1: Hai cay hoan toan giong nhau
    Node* t1 = new Node(15);
    t1->left = new Node(10);
    t1->right = new Node(20);
    t1->left->left = new Node(8);
    t1->left->right = new Node(12);

    Node* t2 = new Node(15);
    t2->left = new Node(10);
    t2->right = new Node(20);
    t2->left->left = new Node(8);
    t2->left->right = new Node(12);

    runTest(1, "Identical trees", t1, t2, true);

    // Test 2: Cung cau truc nhung khac mot gia tri nut la
    t2->left->right->key = 99;
    runTest(2, "Different leaf value", t1, t2, false);

    // Test 3: Hai cay rong va mot cay rong - mot cay khong rong
    runTest(3, "Both trees empty", nullptr, nullptr, true);
    runTest(4, "One empty and one non-empty", t1, nullptr, false);

    // Test 4: Cung tap gia tri nhung khac cau truc (lech trai vs lech phai)
    Node* leftOnly = new Node(1);
    leftOnly->left = new Node(2);

    Node* rightOnly = new Node(1);
    rightOnly->right = new Node(2);

    runTest(5, "Different structures with same values", leftOnly, rightOnly, false);

    freeTree(t1);
    freeTree(t2);
    freeTree(leftOnly);
    freeTree(rightOnly);

    std::cout << "All tests passed!\n";
    return 0;
}

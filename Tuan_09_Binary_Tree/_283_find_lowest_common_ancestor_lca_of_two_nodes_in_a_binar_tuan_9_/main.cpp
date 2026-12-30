#include <cassert>
#include <iostream>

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

// Duyet DFS hau thu tu de tim LCA dong thoi kiem tra su ton tai cua ca n1 va n2
Node* findLCAHelper(Node* root, int n1, int n2, bool& found1, bool& found2) {
    if (root == nullptr) {
        return nullptr;
    }

    // Duyet hai cay con truoc de dam bao cap nhat du found1, found2
    // ngay ca khi mot nut la to tien cua nut con lai
    Node* leftLCA = findLCAHelper(root->left, n1, n2, found1, found2);
    Node* rightLCA = findLCAHelper(root->right, n1, n2, found1, found2);

    if (root->data == n1) {
        found1 = true;
        if (n1 == n2) {
            found2 = true;
        }
        return root;
    }
    if (root->data == n2) {
        found2 = true;
        return root;
    }

    // Neu ca hai nhanh deu tim thay mot nut -> nut hien tai chinh la LCA
    if (leftLCA != nullptr && rightLCA != nullptr) {
        return root;
    }

    return (leftLCA != nullptr) ? leftLCA : rightLCA;
}

Node* findLCA(Node* root, int n1, int n2) {
    bool found1 = false;
    bool found2 = false;
    Node* lca = findLCAHelper(root, n1, n2, found1, found2);
    if (found1 && found2) {
        return lca;
    }
    return nullptr;
}

int main() {
    // Test 1: Cay nhi phan co ban - LCA o 2 nhanh khac nhau va truong hop to tien
    //         1
    //        / \
    //       2   3
    //        \ / \
    //        4 5  6
    //         / \
    //        7   8
    Node* root1 = new Node(1);
    root1->left = new Node(2);
    root1->right = new Node(3);
    root1->left->right = new Node(4);
    root1->right->left = new Node(5);
    root1->right->right = new Node(6);
    root1->right->left->left = new Node(7);
    root1->right->left->right = new Node(8);

    Node* lca1a = findLCA(root1, 4, 7);
    Node* lca1b = findLCA(root1, 3, 8);
    std::cout << "Test 1 (Basic tree: different branches & ancestor case)\n";
    std::cout << "Input: LCA(4, 7) and LCA(3, 8) in 8-node tree\n";
    std::cout << "Output: " << (lca1a ? lca1a->data : -1) << ", "
              << (lca1b ? lca1b->data : -1) << "\n";
    std::cout << "Expected: 1, 3\n\n";
    assert(lca1a != nullptr && lca1a->data == 1);
    assert(lca1b != nullptr && lca1b->data == 3);

    // Test 2: Truong hop bien - cay rong, nut khong ton tai, va n1 == n2
    Node* emptyTree = nullptr;
    Node* lca2Empty = findLCA(emptyTree, 1, 2);
    Node* lca2Missing = findLCA(root1, 4, 99);
    Node* lca2Same = findLCA(root1, 7, 7);
    std::cout << "Test 2 (Edge cases: empty tree, missing node, same node)\n";
    std::cout << "Input: empty(1,2), missing(4,99), same(7,7)\n";
    std::cout << "Output: " << (lca2Empty ? "found" : "nullptr") << ", "
              << (lca2Missing ? "found" : "nullptr") << ", "
              << (lca2Same ? lca2Same->data : -1) << "\n";
    std::cout << "Expected: nullptr, nullptr, 7\n\n";
    assert(lca2Empty == nullptr);
    assert(lca2Missing == nullptr);
    assert(lca2Same != nullptr && lca2Same->data == 7);
    freeTree(root1);

    // Test 3: Cay co gia tri am va tim LCA sau trong cay con
    //        -10
    //        /  \
    //      -5   20
    //     /  \
    //   -20  -1
    //        /
    //      -30
    Node* root3 = new Node(-10);
    root3->left = new Node(-5);
    root3->right = new Node(20);
    root3->left->left = new Node(-20);
    root3->left->right = new Node(-1);
    root3->left->right->left = new Node(-30);

    Node* lca3 = findLCA(root3, -20, -30);
    std::cout << "Test 3 (Special: negative node values)\n";
    std::cout << "Input: LCA(-20, -30)\n";
    std::cout << "Output: " << (lca3 ? lca3->data : 0) << "\n";
    std::cout << "Expected: -5\n\n";
    assert(lca3 != nullptr && lca3->data == -5);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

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

// Kiem tra hai cay con co cau truc doi xung guong voi nhau hay khong
bool isMirrorStructure(Node* leftSub, Node* rightSub) {
    // Ca hai deu rong -> doi xung
    if (leftSub == nullptr && rightSub == nullptr) {
        return true;
    }
    // Chi mot ben rong -> khong doi xung
    if (leftSub == nullptr || rightSub == nullptr) {
        return false;
    }
    // Kiem tra cheo: (trai cua trai vs phai cua phai) va (phai cua trai vs trai cua phai)
    return isMirrorStructure(leftSub->left, rightSub->right) &&
           isMirrorStructure(leftSub->right, rightSub->left);
}

bool hasSymmetricStructure(Node* root) {
    if (root == nullptr) {
        return true;
    }
    return isMirrorStructure(root->left, root->right);
}

int main() {
    // Test 1: Cay co cau truc doi xung (gia tri nut co the khac nhau)
    //        1
    //      /   \
    //     2     3
    //      \   /
    //       4 5
    Node* root1 = new Node(1);
    root1->left = new Node(2);
    root1->right = new Node(3);
    root1->left->right = new Node(4);
    root1->right->left = new Node(5);

    bool out1 = hasSymmetricStructure(root1);
    bool exp1 = true;
    std::cout << "Test 1 (Symmetric structure with distinct values)\n";
    std::cout << "Input: tree [1, left=2(null,4), right=3(5,null)]\n";
    std::cout << "Output: " << (out1 ? "true" : "false") << "\n";
    std::cout << "Expected: " << (exp1 ? "true" : "false") << "\n\n";
    assert(out1 == exp1);
    freeTree(root1);

    // Test 2: Truong hop bien - cay rong va cay 1 nut
    Node* root2Empty = nullptr;
    bool out2Empty = hasSymmetricStructure(root2Empty);
    Node* root2Single = new Node(100);
    bool out2Single = hasSymmetricStructure(root2Single);
    std::cout << "Test 2 (Edge cases: empty tree & single node)\n";
    std::cout << "Input: empty tree, single node [100]\n";
    std::cout << "Output: " << (out2Empty ? "true" : "false") << ", "
              << (out2Single ? "true" : "false") << "\n";
    std::cout << "Expected: true, true\n\n";
    assert(out2Empty == true);
    assert(out2Single == true);
    freeTree(root2Single);

    // Test 3: Cay khong doi xung ve cau truc
    //        1
    //      /   \
    //     2     3
    //    /     /
    //   4     5
    Node* root3 = new Node(1);
    root3->left = new Node(2);
    root3->right = new Node(3);
    root3->left->left = new Node(4);
    root3->right->left = new Node(5);

    bool out3 = hasSymmetricStructure(root3);
    bool exp3 = false;
    std::cout << "Test 3 (Asymmetric structure)\n";
    std::cout << "Input: tree [1, left=2(4,null), right=3(5,null)]\n";
    std::cout << "Output: " << (out3 ? "true" : "false") << "\n";
    std::cout << "Expected: " << (exp3 ? "true" : "false") << "\n\n";
    assert(out3 == exp3);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

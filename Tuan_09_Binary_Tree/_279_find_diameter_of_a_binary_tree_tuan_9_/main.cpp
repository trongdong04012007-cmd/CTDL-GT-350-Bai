#include <algorithm>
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

// Ham DFS hau thu tu: tra ve chieu cao cay con va cap nhat duong kinh lon nhat
// Duong kinh duoc tinh theo so nut tren duong di dai nhat giua 2 nut bat ky
int heightAndDiameter(Node* root, int& maxDiameter) {
    if (root == nullptr) {
        return 0;
    }

    int leftHeight = heightAndDiameter(root->left, maxDiameter);
    int rightHeight = heightAndDiameter(root->right, maxDiameter);

    // Duong kinh di qua nut hien tai bang chieu cao trai + chieu cao phai + 1
    int currentDiameter = leftHeight + rightHeight + 1;
    if (currentDiameter > maxDiameter) {
        maxDiameter = currentDiameter;
    }

    return std::max(leftHeight, rightHeight) + 1;
}

int findDiameter(Node* root) {
    int maxDiameter = 0;
    heightAndDiameter(root, maxDiameter);
    return maxDiameter;
}

int main() {
    // Test 1: Cay nhi phan co ban (duong di dai nhat di qua goc)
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

    int out1 = findDiameter(root1);
    int exp1 = 6; // Duong di 4 - 2 - 1 - 3 - 5 - 7 gom 6 nut
    std::cout << "Test 1 (Basic tree through root)\n";
    std::cout << "Input: 8 nodes [1,2,3,4,5,6,7,8]\n";
    std::cout << "Output: " << out1 << "\n";
    std::cout << "Expected: " << exp1 << "\n\n";
    assert(out1 == exp1);
    freeTree(root1);

    // Test 2: Truong hop bien - cay rong va cay 1 nut
    Node* root2Empty = nullptr;
    int out2Empty = findDiameter(root2Empty);
    int exp2Empty = 0;
    Node* root2Single = new Node(-42);
    int out2Single = findDiameter(root2Single);
    int exp2Single = 1;
    std::cout << "Test 2 (Edge cases: empty tree & single node)\n";
    std::cout << "Input: empty tree, single node [-42]\n";
    std::cout << "Output: " << out2Empty << ", " << out2Single << "\n";
    std::cout << "Expected: " << exp2Empty << ", " << exp2Single << "\n\n";
    assert(out2Empty == exp2Empty);
    assert(out2Single == exp2Single);
    freeTree(root2Single);

    // Test 3: Truong hop dac biet - duong di dai nhat khong di qua goc
    //           1
    //          /
    //         2
    //        / \
    //       4   5
    //      /     \
    //     6       7
    //    /         \
    //   8           9
    Node* root3 = new Node(1);
    root3->left = new Node(2);
    root3->left->left = new Node(4);
    root3->left->right = new Node(5);
    root3->left->left->left = new Node(6);
    root3->left->left->left->left = new Node(8);
    root3->left->right->right = new Node(7);
    root3->left->right->right->right = new Node(9);

    int out3 = findDiameter(root3);
    int exp3 = 7; // Duong di 8 - 6 - 4 - 2 - 5 - 7 - 9 gom 7 nut (qua nut 2)
    std::cout << "Test 3 (Special: longest path does not pass through root)\n";
    std::cout << "Input: left-heavy tree with deep subtree at node 2\n";
    std::cout << "Output: " << out3 << "\n";
    std::cout << "Expected: " << exp3 << "\n\n";
    assert(out3 == exp3);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

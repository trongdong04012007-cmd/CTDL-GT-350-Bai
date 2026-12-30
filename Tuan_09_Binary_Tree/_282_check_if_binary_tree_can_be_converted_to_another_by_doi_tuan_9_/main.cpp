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

// Kiem tra cay X co the chuyen doi thanh cay Y bang bat ky so lan hoan doi con trai/phai hay khong
bool canConvertBySwaps(Node* X, Node* Y) {
    // Ca hai cay deu rong -> giong nhau
    if (X == nullptr && Y == nullptr) {
        return true;
    }
    // Chi mot cay rong hoac gia tri nut goc khac nhau -> khong the chuyen doi
    if (X == nullptr || Y == nullptr || X->data != Y->data) {
        return false;
    }

    // Co 2 kha nang tai nut hien tai:
    // 1. Khong hoan doi: trai-trai va phai-phai chuyen doi duoc cho nhau
    // 2. Co hoan doi: trai-phai va phai-trai chuyen doi duoc cho nhau
    bool noSwap = canConvertBySwaps(X->left, Y->left) &&
                  canConvertBySwaps(X->right, Y->right);
    bool withSwap = canConvertBySwaps(X->left, Y->right) &&
                    canConvertBySwaps(X->right, Y->left);

    return noSwap || withSwap;
}

int main() {
    // Test 1: Hai cay co the chuyen doi cho nhau bang mot so phep hoan doi
    // Cay X:          Cay Y:
    //       6               6
    //     /   \           /   \
    //    3     8         8     3
    //   / \   / \       / \   / \
    //  1   7 4   2     2   4 7   1
    //           / \   / \
    //          5   9 9   5 (hoan doi tai 6, 3, 2; giu nguyen hoac doi tai 8)
    Node* X1 = new Node(6);
    X1->left = new Node(3);
    X1->right = new Node(8);
    X1->left->left = new Node(1);
    X1->left->right = new Node(7);
    X1->right->left = new Node(4);
    X1->right->right = new Node(2);
    X1->right->right->left = new Node(5);
    X1->right->right->right = new Node(9);

    Node* Y1 = new Node(6);
    Y1->left = new Node(8);
    Y1->right = new Node(3);
    Y1->left->left = new Node(2);
    Y1->left->right = new Node(4);
    Y1->left->left->left = new Node(9);
    Y1->left->left->right = new Node(5);
    Y1->right->left = new Node(7);
    Y1->right->right = new Node(1);

    bool out1 = canConvertBySwaps(X1, Y1);
    bool exp1 = true;
    std::cout << "Test 1 (Convertible trees by multiple child swaps)\n";
    std::cout << "Input: 9-node tree X1 and swapped tree Y1\n";
    std::cout << "Output: " << (out1 ? "true" : "false") << "\n";
    std::cout << "Expected: " << (exp1 ? "true" : "false") << "\n\n";
    assert(out1 == exp1);
    freeTree(X1);
    freeTree(Y1);

    // Test 2: Truong hop bien - cay rong, mot cay rong, va cay 1 nut
    Node* X2a = nullptr;
    Node* Y2a = nullptr;
    Node* X2b = new Node(5);
    Node* Y2b = new Node(5);

    bool out2Empty = canConvertBySwaps(X2a, Y2a);
    bool out2MismatchNull = canConvertBySwaps(X2a, Y2b);
    bool out2Single = canConvertBySwaps(X2b, Y2b);
    std::cout << "Test 2 (Edge cases: both empty, one empty, single equal node)\n";
    std::cout << "Input: (null,null), (null,5), (5,5)\n";
    std::cout << "Output: " << (out2Empty ? "true" : "false") << ", "
              << (out2MismatchNull ? "true" : "false") << ", "
              << (out2Single ? "true" : "false") << "\n";
    std::cout << "Expected: true, false, true\n\n";
    assert(out2Empty == true);
    assert(out2MismatchNull == false);
    assert(out2Single == true);
    freeTree(X2b);
    freeTree(Y2b);

    // Test 3: Truong hop dac biet - cung tap gia tri & trung lap, nhung khong the chuyen doi
    // Cay X3:          Cay Y3:
    //      -1              -1
    //     /  \            /  \
    //    2    2          2    2
    //   /    /          / \
    //  3    4          3   4
    Node* X3 = new Node(-1);
    X3->left = new Node(2);
    X3->right = new Node(2);
    X3->left->left = new Node(3);
    X3->right->left = new Node(4);

    Node* Y3 = new Node(-1);
    Y3->left = new Node(2);
    Y3->right = new Node(2);
    Y3->left->left = new Node(3);
    Y3->left->right = new Node(4);

    bool out3 = canConvertBySwaps(X3, Y3);
    bool exp3 = false;
    std::cout << "Test 3 (Special: duplicate/negative values, non-convertible structure)\n";
    std::cout << "Input: X3 and Y3 with same multiset {-1, 2, 2, 3, 4} but different parent-child links\n";
    std::cout << "Output: " << (out3 ? "true" : "false") << "\n";
    std::cout << "Expected: " << (exp3 ? "true" : "false") << "\n\n";
    assert(out3 == exp3);
    freeTree(X3);
    freeTree(Y3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

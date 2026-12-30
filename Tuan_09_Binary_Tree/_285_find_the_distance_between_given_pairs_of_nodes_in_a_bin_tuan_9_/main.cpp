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

// Tim LCA va kiem tra ca n1 va n2 deu co mat trong cay
Node* findLCAHelper(Node* root, int n1, int n2, bool& found1, bool& found2) {
    if (root == nullptr) {
        return nullptr;
    }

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

    if (leftLCA != nullptr && rightLCA != nullptr) {
        return root;
    }
    return (leftLCA != nullptr) ? leftLCA : rightLCA;
}

// Tim khoang cach (so canh) tu mot nut goc bat dau toi nut co gia tri target
int findLevel(Node* root, int target, int level) {
    if (root == nullptr) {
        return -1;
    }
    if (root->data == target) {
        return level;
    }

    int leftLevel = findLevel(root->left, target, level + 1);
    if (leftLevel != -1) {
        return leftLevel;
    }
    return findLevel(root->right, target, level + 1);
}

// Tra ve khoang cach (so canh) giua n1 va n2; tra ve -1 neu mot trong hai nut khong ton tai
int findDistance(Node* root, int n1, int n2) {
    bool found1 = false;
    bool found2 = false;
    Node* lca = findLCAHelper(root, n1, n2, found1, found2);
    if (!found1 || !found2 || lca == nullptr) {
        return -1;
    }

    int d1 = findLevel(lca, n1, 0);
    int d2 = findLevel(lca, n2, 0);
    return d1 + d2;
}

int main() {
    // Test 1: Cay nhi phan co ban - cap nut khac nhanh va cap nut cung nhanh
    //         1
    //       /   \
    //      2     3
    //     / \   / \
    //    4   5 6   7
    //         /
    //        8
    Node* root1 = new Node(1);
    root1->left = new Node(2);
    root1->right = new Node(3);
    root1->left->left = new Node(4);
    root1->left->right = new Node(5);
    root1->right->left = new Node(6);
    root1->right->right = new Node(7);
    root1->right->left->left = new Node(8);

    int d1a = findDistance(root1, 4, 8); // 4-2-1-3-6-8 -> 5 canh
    int d1b = findDistance(root1, 3, 8); // 3-6-8 -> 2 canh
    int d1c = findDistance(root1, 4, 5); // 4-2-5 -> 2 canh
    std::cout << "Test 1 (Basic tree distances)\n";
    std::cout << "Input: dist(4,8), dist(3,8), dist(4,5)\n";
    std::cout << "Output: " << d1a << ", " << d1b << ", " << d1c << "\n";
    std::cout << "Expected: 5, 2, 2\n\n";
    assert(d1a == 5);
    assert(d1b == 2);
    assert(d1c == 2);

    // Test 2: Truong hop bien - cay rong, 1 nut (n1 == n2), va nut khong ton tai
    Node* emptyTree = nullptr;
    int d2Empty = findDistance(emptyTree, 1, 2);
    Node* singleTree = new Node(10);
    int d2Same = findDistance(singleTree, 10, 10);
    int d2Missing = findDistance(root1, 4, 99);
    std::cout << "Test 2 (Edge cases: empty tree, same node, missing node)\n";
    std::cout << "Input: empty(1,2), single(10,10), missing(4,99)\n";
    std::cout << "Output: " << d2Empty << ", " << d2Same << ", " << d2Missing << "\n";
    std::cout << "Expected: -1, 0, -1\n\n";
    assert(d2Empty == -1);
    assert(d2Same == 0);
    assert(d2Missing == -1);
    freeTree(root1);
    freeTree(singleTree);

    // Test 3: Truong hop dac biet - cay lech voi gia tri am
    //    -100 -> left(-50) -> right(-25) -> left(-10)
    Node* root3 = new Node(-100);
    root3->left = new Node(-50);
    root3->left->right = new Node(-25);
    root3->left->right->left = new Node(-10);

    int d3 = findDistance(root3, -100, -10);
    std::cout << "Test 3 (Special: skewed tree with negative values)\n";
    std::cout << "Input: dist(-100, -10)\n";
    std::cout << "Output: " << d3 << "\n";
    std::cout << "Expected: 3\n\n";
    assert(d3 == 3);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

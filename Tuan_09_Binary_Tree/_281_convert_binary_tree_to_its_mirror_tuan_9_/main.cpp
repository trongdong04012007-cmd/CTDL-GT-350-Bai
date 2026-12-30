#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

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

// Chuyen doi cay nhi phan thanh anh guong cua chinh no (in-place)
void convertToMirror(Node* root) {
    if (root == nullptr) {
        return;
    }

    // Chuyen doi de quy hai cay con truoc (hoac sau khi hoan doi deu duoc)
    convertToMirror(root->left);
    convertToMirror(root->right);

    // Hoan doi con trai va con phai cua nut hien tai
    std::swap(root->left, root->right);
}

// Kiem tra hai cay co giong het nhau ve ca cau truc va gia tri hay khong
bool areTreesIdentical(Node* a, Node* b) {
    if (a == nullptr && b == nullptr) {
        return true;
    }
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return (a->data == b->data) &&
           areTreesIdentical(a->left, b->left) &&
           areTreesIdentical(a->right, b->right);
}

void collectPreorder(Node* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    out.push_back(root->data);
    collectPreorder(root->left, out);
    collectPreorder(root->right, out);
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

int main() {
    // Test 1: Cay nhi phan day du 7 nut
    //       1                  1
    //     /   \              /   \
    //    2     3     ==>    3     2
    //   / \   / \          / \   / \
    //  4   5 6   7        7   6 5   4
    Node* root1 = new Node(1);
    root1->left = new Node(2);
    root1->right = new Node(3);
    root1->left->left = new Node(4);
    root1->left->right = new Node(5);
    root1->right->left = new Node(6);
    root1->right->right = new Node(7);

    Node* expected1 = new Node(1);
    expected1->left = new Node(3);
    expected1->right = new Node(2);
    expected1->left->left = new Node(7);
    expected1->left->right = new Node(6);
    expected1->right->left = new Node(5);
    expected1->right->right = new Node(4);

    convertToMirror(root1);
    std::vector<int> outPre1;
    std::vector<int> expPre1;
    collectPreorder(root1, outPre1);
    collectPreorder(expected1, expPre1);

    std::cout << "Test 1 (Full binary tree mirror)\n";
    std::cout << "Input preorder: [1, 2, 4, 5, 3, 6, 7]\n";
    std::cout << "Output preorder: ";
    printVector(outPre1);
    std::cout << "\nExpected preorder: ";
    printVector(expPre1);
    std::cout << "\n\n";
    assert(areTreesIdentical(root1, expected1));
    freeTree(root1);
    freeTree(expected1);

    // Test 2: Truong hop bien - cay rong va cay 1 nut
    Node* root2Empty = nullptr;
    convertToMirror(root2Empty);
    Node* root2Single = new Node(-7);
    convertToMirror(root2Single);
    std::cout << "Test 2 (Edge cases: empty tree & single node)\n";
    std::cout << "Input: empty tree, single node [-7]\n";
    std::cout << "Output: nullptr, root=" << root2Single->data << "\n";
    std::cout << "Expected: nullptr, root=-7\n\n";
    assert(root2Empty == nullptr);
    assert(root2Single != nullptr && root2Single->data == -7 &&
           root2Single->left == nullptr && root2Single->right == nullptr);
    freeTree(root2Single);

    // Test 3: Cay lech voi gia tri am & trung lap; chuyen doi 2 lan phai ve cay goc
    //     -5                 -5
    //    /                  /  \ (chi ben phai)
    //   10        ==>           10
    //     \                    /
    //     -5                 -5
    Node* root3 = new Node(-5);
    root3->left = new Node(10);
    root3->left->right = new Node(-5);

    Node* original3 = new Node(-5);
    original3->left = new Node(10);
    original3->left->right = new Node(-5);

    Node* expected3 = new Node(-5);
    expected3->right = new Node(10);
    expected3->right->left = new Node(-5);

    convertToMirror(root3);
    assert(areTreesIdentical(root3, expected3));
    std::vector<int> outPre3;
    std::vector<int> expPre3;
    collectPreorder(root3, outPre3);
    collectPreorder(expected3, expPre3);

    // Dao guong lan 2 phai quay lai cay ban dau
    convertToMirror(root3);
    assert(areTreesIdentical(root3, original3));

    std::cout << "Test 3 (Skewed tree with negative/duplicate values + double mirror)\n";
    std::cout << "Input: skewed [-5 -> left 10 -> right -5]\n";
    std::cout << "Output after 1st mirror preorder: ";
    printVector(outPre3);
    std::cout << "\nExpected after 1st mirror preorder: ";
    printVector(expPre3);
    std::cout << " (and 2nd mirror restores original)\n\n";

    freeTree(root3);
    freeTree(original3);
    freeTree(expected3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

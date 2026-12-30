#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Node {
    int val;
    Node* left;
    Node* right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Chuyen cay nhi phan thuong sang bieu dien Left-Child Right-Sibling (LCRS)
// Quy uoc: left tro toi con dau tien, right tro toi anh em ke tiep (sibling)
void convertToLCRS(Node* root) {
    if (!root) return;

    // Chuyen doi de quy hai cay con truoc
    convertToLCRS(root->left);
    convertToLCRS(root->right);

    if (!root->left) {
        // Neu khong co con trai, con phai tro thanh con dau tien
        root->left = root->right;
    } else {
        // Con phai cu tro thanh anh em ke tiep cua con trai
        // Sau convertToLCRS(root->left), root->left->right luon la nullptr
        root->left->right = root->right;
    }

    // Nut goc hien tai khong con con tro anh em phai o muc nay
    root->right = nullptr;
}

// Duyet tien thu tu (Root -> First Child -> Next Sibling)
void preorder(const Node* root, std::vector<int>& out) {
    if (!root) return;
    out.push_back(root->val);
    preorder(root->left, out);
    preorder(root->right, out);
}

// Tao chuoi mo ta tung nut: val(L:firstChild, R:nextSibling) theo thu tu preorder
void serializeLCRS(const Node* root, std::ostringstream& oss) {
    if (!root) return;
    oss << root->val << "(L:";
    if (root->left) {
        oss << root->left->val;
    } else {
        oss << "null";
    }
    oss << ",R:";
    if (root->right) {
        oss << root->right->val;
    } else {
        oss << "null";
    }
    oss << ") ";
    serializeLCRS(root->left, oss);
    serializeLCRS(root->right, oss);
}

std::string vecToStr(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Cay nhi phan day du 3 muc (1 -> 2,3; 2 -> 4,5; 3 -> 6,7)
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->left = new Node(6);
        root->right->right = new Node(7);

        convertToLCRS(root);

        std::vector<int> pre;
        preorder(root, pre);
        std::vector<int> expectedPre = {1, 2, 4, 5, 3, 6, 7};

        std::ostringstream oss;
        serializeLCRS(root, oss);

        std::cout << "Test 1:\n";
        std::cout << "  Input: Full binary tree [1, 2, 3, 4, 5, 6, 7]\n";
        std::cout << "  Output (LCRS Preorder): " << vecToStr(pre) << "\n";
        std::cout << "  Output (Links): " << oss.str() << "\n";
        std::cout << "  Expected (LCRS Preorder): " << vecToStr(expectedPre) << "\n";

        assert(pre == expectedPre);
        assert(root->left && root->left->val == 2 && root->right == nullptr);
        assert(root->left->left && root->left->left->val == 4);
        assert(root->left->right && root->left->right->val == 3);
        assert(root->left->left->right && root->left->left->right->val == 5);
        assert(root->left->right->left && root->left->right->left->val == 6);
        assert(root->left->right->left->right && root->left->right->left->right->val == 7);

        freeTree(root);
    }

    // Test 2: Cay rong (nullptr) va cay 1 nut
    {
        Node* emptyRoot = nullptr;
        convertToLCRS(emptyRoot);
        assert(emptyRoot == nullptr);

        Node* single = new Node(10);
        convertToLCRS(single);
        assert(single->val == 10 && single->left == nullptr && single->right == nullptr);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [10]\n";
        std::cout << "  Output: Empty=null, Single=10(L:null,R:null)\n";
        std::cout << "  Expected: Empty=null, Single=10(L:null,R:null)\n";

        freeTree(single);
    }

    // Test 3: Cay lech voi nut chi co con phai (1 -> R:2, 2 -> L:3) va cay khuyet (1 -> L:2(R:4), R:3)
    {
        Node* rootA = new Node(1);
        rootA->right = new Node(2);
        rootA->right->left = new Node(3);
        convertToLCRS(rootA);

        assert(rootA->right == nullptr);
        assert(rootA->left && rootA->left->val == 2 && rootA->left->right == nullptr);
        assert(rootA->left->left && rootA->left->left->val == 3);

        Node* rootB = new Node(1);
        rootB->left = new Node(2);
        rootB->right = new Node(3);
        rootB->left->right = new Node(4);
        convertToLCRS(rootB);

        std::vector<int> preB;
        preorder(rootB, preB);
        std::vector<int> expectedPreB = {1, 2, 4, 3};

        std::cout << "Test 3:\n";
        std::cout << "  Input: Asymmetric trees (right-only child & missing left grandchild)\n";
        std::cout << "  Output (Tree B Preorder): " << vecToStr(preB) << "\n";
        std::cout << "  Expected (Tree B Preorder): " << vecToStr(expectedPreB) << "\n";

        assert(preB == expectedPreB);
        assert(rootB->left->val == 2 && rootB->right == nullptr);
        assert(rootB->left->left->val == 4 && rootB->left->right->val == 3);
        assert(rootB->left->left->right == nullptr);

        freeTree(rootA);
        freeTree(rootB);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

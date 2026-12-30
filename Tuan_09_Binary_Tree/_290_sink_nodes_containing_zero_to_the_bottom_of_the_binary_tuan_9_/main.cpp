#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Day mot nut co gia tri 0 xuong duoi bang cach doi cho voi con khac 0
void sink(Node* root) {
    if (root == nullptr) {
        return;
    }
    if (root->left != nullptr && root->left->data != 0) {
        std::swap(root->data, root->left->data);
        sink(root->left);
    } else if (root->right != nullptr && root->right->data != 0) {
        std::swap(root->data, root->right->data);
        sink(root->right);
    }
}

// Duyet hau tu (Postorder) de dam bao cac cay con da chim het so 0 truoc khi xu ly nut cha
void sinkZeroNodes(Node* root) {
    if (root == nullptr) {
        return;
    }
    sinkZeroNodes(root->left);
    sinkZeroNodes(root->right);

    if (root->data == 0) {
        sink(root);
    }
}

// Kiem tra bat bien: moi nut con cua nut co gia tri 0 deu phai co gia tri 0 (neu ton tai)
bool verifyZeroSunk(Node* root, bool underZero) {
    if (root == nullptr) {
        return true;
    }
    if (underZero && root->data != 0) {
        return false;
    }
    bool nextUnderZero = underZero || (root->data == 0);
    return verifyZeroSunk(root->left, nextUnderZero) &&
           verifyZeroSunk(root->right, nextUnderZero);
}

void collectAllValues(Node* root, std::vector<int>& vals) {
    if (root == nullptr) {
        return;
    }
    vals.push_back(root->data);
    collectAllValues(root->left, vals);
    collectAllValues(root->right, vals);
}

void inorder(Node* root, std::vector<int>& vals) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left, vals);
    vals.push_back(root->data);
    inorder(root->right, vals);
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
    // Test 1: Cay kinh dien co nhieu nut 0 o cac tang tren
    {
        Node* root = new Node(0);
        root->left = new Node(1);
        root->right = new Node(0);
        root->right->left = new Node(0);
        root->right->right = new Node(2);
        root->right->left->left = new Node(3);
        root->right->left->right = new Node(4);

        std::vector<int> beforeVals;
        collectAllValues(root, beforeVals);
        std::sort(beforeVals.begin(), beforeVals.end());

        sinkZeroNodes(root);

        std::vector<int> afterVals;
        collectAllValues(root, afterVals);
        std::sort(afterVals.begin(), afterVals.end());

        std::vector<int> inOrderAfter;
        inorder(root, inOrderAfter);
        // Truoc: goc 0 doi cho voi con trai 1 -> trai la 0, goc la 1.
        // Phai: 0(3,4) -> 3(0,4); roi 0(3,2) -> 3(0,2) -> 3(4(0,0), 2).
        // Inorder mong doi: [0, 1, 0, 4, 0, 3, 2]
        std::vector<int> expectedInorder = {0, 1, 0, 4, 0, 3, 2};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [0, 1, 0, null, null, 0, 2, 3, 4]\n";
        std::cout << "Output (inorder): ";
        printVector(inOrderAfter);
        std::cout << "\nExpected (inorder): ";
        printVector(expectedInorder);
        std::cout << "\n\n";

        assert(verifyZeroSunk(root, false));
        assert(beforeVals == afterVals);
        assert(inOrderAfter == expectedInorder);
        freeTree(root);
    }

    // Test 2: Cay rong va cay toan so 0
    {
        sinkZeroNodes(nullptr);
        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\nOutput: []\nExpected: []\n\n";

        Node* allZero = new Node(0);
        allZero->left = new Node(0);
        allZero->right = new Node(0);
        sinkZeroNodes(allZero);

        std::vector<int> inOrderAfter;
        inorder(allZero, inOrderAfter);
        std::vector<int> expected = {0, 0, 0};

        std::cout << "Test 2b (All zeros)\n";
        std::cout << "Input: [0, 0, 0]\n";
        std::cout << "Output (inorder): ";
        printVector(inOrderAfter);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(verifyZeroSunk(allZero, false));
        assert(inOrderAfter == expected);
        freeTree(allZero);
    }

    // Test 3: Cay co so am va khong co so 0 o la nhung co so 0 o goc
    {
        Node* root = new Node(0);
        root->left = new Node(0);
        root->left->left = new Node(-5);
        root->right = new Node(8);

        std::vector<int> beforeVals;
        collectAllValues(root, beforeVals);
        std::sort(beforeVals.begin(), beforeVals.end());

        sinkZeroNodes(root);

        std::vector<int> afterVals;
        collectAllValues(root, afterVals);
        std::sort(afterVals.begin(), afterVals.end());

        std::vector<int> inOrderAfter;
        inorder(root, inOrderAfter);
        // -5 troi len root->left, roi troi len root -> root=-5, left=0, left->left=0, right=8
        std::vector<int> expected = {0, 0, -5, 8};

        std::cout << "Test 3\n";
        std::cout << "Input: Tree [0, 0, 8, -5]\n";
        std::cout << "Output (inorder): ";
        printVector(inOrderAfter);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(verifyZeroSunk(root, false));
        assert(beforeVals == afterVals);
        assert(inOrderAfter == expected);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

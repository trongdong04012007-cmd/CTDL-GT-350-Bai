#include <cassert>
#include <iostream>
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

// Cat tia cay: xoa moi nut chi nam tren cac duong di tu goc den la co tong < k
Node* truncateHelper(Node* root, long long k, long long currentSum) {
    if (root == nullptr) {
        return nullptr;
    }

    currentSum += root->data;

    // Neu nut ban dau la nut la: giu lai khi va chi khi tong duong di >= k
    if (root->left == nullptr && root->right == nullptr) {
        if (currentSum < k) {
            delete root;
            return nullptr;
        }
        return root;
    }

    // De quy cat tia hai cay con
    root->left = truncateHelper(root->left, k, currentSum);
    root->right = truncateHelper(root->right, k, currentSum);

    // Neu ca hai cay con deu bi xoa het thi khong con duong di nao qua root dat >= k
    if (root->left == nullptr && root->right == nullptr) {
        delete root;
        return nullptr;
    }

    return root;
}

Node* truncateTree(Node* root, long long k) {
    return truncateHelper(root, k, 0LL);
}

void inorder(Node* root, std::vector<int>& out) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left, out);
    out.push_back(root->data);
    inorder(root->right, out);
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
    // Test 1: Cay tieu chuan voi K = 20
    {
        Node* root = new Node(6);
        root->left = new Node(3);
        root->right = new Node(8);
        root->right->left = new Node(4);
        root->right->right = new Node(2);
        root->right->left->left = new Node(1);
        root->right->left->right = new Node(7);
        root->right->right->right = new Node(3);

        root = truncateTree(root, 20);
        std::vector<int> out;
        inorder(root, out);
        // Chi giu duong 6 -> 8 -> 4 -> 7 (tong = 25)
        std::vector<int> expected = {6, 4, 7, 8};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [6, 3, 8, null, null, 4, 2, 1, 7, null, 3], K = 20\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    // Test 2: Cat tia toan bo cay khi K qua lon (va cay rong)
    {
        Node* emptyRoot = truncateTree(nullptr, 5);
        assert(emptyRoot == nullptr);

        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root = truncateTree(root, 10);

        std::vector<int> out;
        inorder(root, out);
        std::vector<int> expected;

        std::cout << "Test 2\n";
        std::cout << "Input: Tree [1, 2, 3], K = 10\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(root == nullptr);
        assert(out == expected);
    }

    // Test 3: Cay co gia tri am khien tong tai nut trong >= K nhung tong den la < K
    {
        Node* root = new Node(10);
        root->left = new Node(-8);
        root->right = new Node(-2);
        root->right->right = new Node(1);

        // Duong 10 -> -8 co tong = 2 < 5
        // Duong 10 -> -2 -> 1 co tong = 9 >= 5
        root = truncateTree(root, 5);
        std::vector<int> out;
        inorder(root, out);
        std::vector<int> expected = {10, -2, 1};

        std::cout << "Test 3\n";
        std::cout << "Input: Tree [10, -8, -2, null, null, null, 1], K = 5\n";
        std::cout << "Output (inorder): ";
        printVector(out);
        std::cout << "\nExpected (inorder): ";
        printVector(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

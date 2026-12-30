#include <iostream>
#include <vector>
#include <cassert>

// Cau truc nut BST
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay BST
void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Chen gia tri vao BST va cap nhat phan tu ke can lon hon nho nhat (inorder successor)
Node* insertAndFindSuccessor(Node* root, int val, int& successor) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->data) {
        // Nut hien tai lon hon val -> la ung vien cho least greater element
        successor = root->data;
        root->left = insertAndFindSuccessor(root->left, val, successor);
    } else if (val > root->data) {
        root->right = insertAndFindSuccessor(root->right, val, successor);
    } else {
        // Neu trung gia tri, khong cap nhat successor, tim tiep ben nhanh phai
        // (khong can tao them nut trung lap de giu cay gon)
        if (root->right != nullptr) {
            insertAndFindSuccessor(root->right, val, successor);
        }
    }
    return root;
}

// Thay the moi phan tu bang phan tu nho nhat lon hon no o ben phai
std::vector<int> replaceWithLeastGreater(const std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    std::vector<int> result(n, -1);
    Node* root = nullptr;

    // Duyet nguoc tu phai sang trai de BST luon chua cac phan tu ben phai
    for (int i = n - 1; i >= 0; --i) {
        int successor = -1;
        root = insertAndFindSuccessor(root, arr[i], successor);
        result[i] = successor;
    }

    deleteTree(root);
    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

void runTest(int testId, const std::vector<int>& input, const std::vector<int>& expected) {
    std::vector<int> output = replaceWithLeastGreater(input);
    std::cout << "Test " << testId << ":\n";
    std::cout << "  Input:    ";
    printVector(input);
    std::cout << "\n  Output:   ";
    printVector(output);
    std::cout << "\n  Expected: ";
    printVector(expected);
    std::cout << "\n\n";
    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban gom nhieu phan tu
    int a1[] = {8, 58, 71, 18, 31, 32, 63, 92, 43, 3, 91, 93, 25, 80, 28};
    int e1[] = {18, 63, 80, 25, 32, 43, 80, 93, 80, 25, 93, -1, 28, -1, -1};
    runTest(1, std::vector<int>(a1, a1 + 15), std::vector<int>(e1, e1 + 15));

    // Test 2: Mang giam dan hoan toan (khong co phan tu lon hon ben phai) & mang 1 phan tu
    int a2[] = {50, 40, 30, 20, 10};
    int e2[] = {-1, -1, -1, -1, -1};
    runTest(2, std::vector<int>(a2, a2 + 5), std::vector<int>(e2, e2 + 5));

    // Test 3: Truong hop co so am, so trung lap va mang rong
    int a3[] = {-5, 5, 5, -10, 0, 5, 10};
    int e3[] = {0, 10, 10, 0, 5, 10, -1};
    runTest(3, std::vector<int>(a3, a3 + 7), std::vector<int>(e3, e3 + 7));

    runTest(4, std::vector<int>(), std::vector<int>());

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <cassert>
#include <iostream>
#include <unordered_map>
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

// Tinh tong lon nhat tu nut hien tai xuong la, dong thoi luu nhanh con toi uu
long long computeMaxDown(Node* root, std::unordered_map<const Node*, Node*>& nextChild) {
    if (root->left == nullptr && root->right == nullptr) {
        nextChild[root] = nullptr;
        return root->data;
    }

    bool hasLeft = (root->left != nullptr);
    bool hasRight = (root->right != nullptr);

    long long bestSub = 0;
    if (hasLeft && hasRight) {
        long long leftMax = computeMaxDown(root->left, nextChild);
        long long rightMax = computeMaxDown(root->right, nextChild);
        if (leftMax >= rightMax) {
            bestSub = leftMax;
            nextChild[root] = root->left;
        } else {
            bestSub = rightMax;
            nextChild[root] = root->right;
        }
    } else if (hasLeft) {
        bestSub = computeMaxDown(root->left, nextChild);
        nextChild[root] = root->left;
    } else {
        bestSub = computeMaxDown(root->right, nextChild);
        nextChild[root] = root->right;
    }

    return root->data + bestSub;
}

bool findMaxSumRootToLeaf(Node* root, long long& maxSum, std::vector<int>& path) {
    path.clear();
    if (root == nullptr) {
        maxSum = 0;
        return false;
    }

    std::unordered_map<const Node*, Node*> nextChild;
    maxSum = computeMaxDown(root, nextChild);

    // Truy vet duong di tu goc xuong la theo bang nextChild
    Node* curr = root;
    while (curr != nullptr) {
        path.push_back(curr->data);
        curr = nextChild[curr];
    }
    return true;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan co ban voi nhieu nhanh
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(8);
        root->left->right = new Node(4);
        root->right->left = new Node(5);
        root->right->right = new Node(6);
        root->left->right->left = new Node(10);
        root->right->left->left = new Node(7);
        root->right->left->right = new Node(9);
        root->right->right->right = new Node(5);

        long long maxSum = 0;
        std::vector<int> path;
        bool ok = findMaxSumRootToLeaf(root, maxSum, path);
        // Duong 1 -> 3 -> 5 -> 9 co tong = 18
        std::vector<int> expectedPath = {1, 3, 5, 9};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [1, 2, 3, 8, 4, 5, 6, ...]\n";
        std::cout << "Output: sum = " << maxSum << ", path = ";
        printVector(path);
        std::cout << "\nExpected: sum = 18, path = ";
        printVector(expectedPath);
        std::cout << "\n\n";

        assert(ok);
        assert(maxSum == 18);
        assert(path == expectedPath);
        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        long long maxSum = 0;
        std::vector<int> path;
        bool okEmpty = findMaxSumRootToLeaf(nullptr, maxSum, path);
        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\nOutput: found = false\nExpected: found = false\n\n";
        assert(!okEmpty);
        assert(path.empty());

        Node* single = new Node(-7);
        bool okSingle = findMaxSumRootToLeaf(single, maxSum, path);
        std::vector<int> expectedSingle = {-7};

        std::cout << "Test 2b (Single negative node)\n";
        std::cout << "Input: [-7]\n";
        std::cout << "Output: sum = " << maxSum << ", path = ";
        printVector(path);
        std::cout << "\nExpected: sum = -7, path = ";
        printVector(expectedSingle);
        std::cout << "\n\n";

        assert(okSingle);
        assert(maxSum == -7);
        assert(path == expectedSingle);
        freeTree(single);
    }

    // Test 3: Cay co cac gia tri am (bat buoc phai di toi nut la)
    {
        Node* root = new Node(5);
        root->left = new Node(-10);
        root->right = new Node(-2);
        root->right->left = new Node(-3);
        root->right->right = new Node(-1);

        long long maxSum = 0;
        std::vector<int> path;
        bool ok = findMaxSumRootToLeaf(root, maxSum, path);
        // Cac duong di den la:
        // 5 -> -10 (sum = -5)
        // 5 -> -2 -> -3 (sum = 0)
        // 5 -> -2 -> -1 (sum = 2)
        std::vector<int> expectedPath = {5, -2, -1};

        std::cout << "Test 3\n";
        std::cout << "Input: Tree [5, -10, -2, null, null, -3, -1]\n";
        std::cout << "Output: sum = " << maxSum << ", path = ";
        printVector(path);
        std::cout << "\nExpected: sum = 2, path = ";
        printVector(expectedPath);
        std::cout << "\n\n";

        assert(ok);
        assert(maxSum == 2);
        assert(path == expectedPath);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

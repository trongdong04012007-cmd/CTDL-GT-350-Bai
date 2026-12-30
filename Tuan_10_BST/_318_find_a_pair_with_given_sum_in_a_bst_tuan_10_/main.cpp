#include <iostream>
#include <vector>
#include <stack>
#include <utility>
#include <cassert>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

Node* insertBST(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);
    }
    if (key < root->data) {
        root->left = insertBST(root->left, key);
    } else if (key > root->data) {
        root->right = insertBST(root->right, key);
    }
    return root;
}

Node* buildBST(const std::vector<int>& keys) {
    Node* root = nullptr;
    for (size_t i = 0; i < keys.size(); ++i) {
        root = insertBST(root, keys[i]);
    }
    return root;
}

void freeBST(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

void pushLeftSpine(Node* node, std::stack<Node*>& st) {
    while (node != nullptr) {
        st.push(node);
        node = node->left;
    }
}

void pushRightSpine(Node* node, std::stack<Node*>& st) {
    while (node != nullptr) {
        st.push(node);
        node = node->right;
    }
}

// Tim cap nut khac nhau co tong bang target bang ky thuat 2 con tro tren BST
// Do phuc tap: O(n) thoi gian, O(h) khong gian (khong can trai mang O(n))
bool findPairWithSum(Node* root, int target, std::pair<int, int>& outPair) {
    if (root == nullptr) {
        return false;
    }

    std::stack<Node*> leftSt;   // Inorder: tu nho den lon
    std::stack<Node*> rightSt;  // Reverse Inorder: tu lon den nho

    pushLeftSpine(root, leftSt);
    pushRightSpine(root, rightSt);

    while (!leftSt.empty() && !rightSt.empty()) {
        Node* l = leftSt.top();
        Node* r = rightSt.top();

        // Hai con tro da gap nhau hoac vuot qua nhau -> khong con cap hop le
        if (l == r || l->data > r->data) {
            break;
        }

        long long sum = static_cast<long long>(l->data) + static_cast<long long>(r->data);
        if (sum == static_cast<long long>(target)) {
            outPair = std::make_pair(l->data, r->data);
            return true;
        } else if (sum < static_cast<long long>(target)) {
            leftSt.pop();
            pushLeftSpine(l->right, leftSt);
        } else {
            rightSt.pop();
            pushRightSpine(r->left, rightSt);
        }
    }
    return false;
}

void runPairTest(const char* name, Node* root, int target, bool expFound) {
    std::pair<int, int> p(0, 0);
    bool found = findPairWithSum(root, target, p);

    std::cout << name << " - Target: " << target << " | Output: ";
    if (found) {
        std::cout << "(" << p.first << ", " << p.second << ")";
    } else {
        std::cout << "NOT FOUND";
    }
    std::cout << " | Expected: " << (expFound ? "FOUND (sum matches)" : "NOT FOUND") << "\n";

    assert(found == expFound);
    if (expFound) {
        assert(static_cast<long long>(p.first) + static_cast<long long>(p.second) ==
               static_cast<long long>(target));
        assert(p.first != p.second);
    }
}

int main() {
    // Test 1: Ton tai cap co tong bang target trong BST chuan
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        Node* root = buildBST(keys);

        runPairTest("Test 1a", root, 28, true); // vi du (8, 20)
        runPairTest("Test 1b", root, 32, true); // vi du (12, 20)

        freeBST(root);
    }

    // Test 2: Khong tim thay, khong tu ghep chinh minh, cay rong va 1 nut
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        Node* root = buildBST(keys);
        runPairTest("Test 2a (No pair)", root, 100, false);
        // 8 + 8 = 16 nhung chi co 1 nut 8 va khong co cap khac nhau nao tong 16
        runPairTest("Test 2b (No self-pair)", root, 16, false);
        freeBST(root);

        Node* emptyRoot = nullptr;
        runPairTest("Test 2c (Empty)", emptyRoot, 10, false);

        Node* singleRoot = buildBST(std::vector<int>{10});
        runPairTest("Test 2d (Single)", singleRoot, 20, false);
        freeBST(singleRoot);
    }

    // Test 3: BST chua khoa am va duong
    {
        std::vector<int> keys = {-15, -20, -5, -10, 0, 5};
        Node* root = buildBST(keys);

        runPairTest("Test 3a (Negatives)", root, -15, true); // (-20, 5)
        runPairTest("Test 3b (Negatives)", root, -30, true); // (-20, -10)
        runPairTest("Test 3c (Negatives miss)", root, -50, false);

        freeBST(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

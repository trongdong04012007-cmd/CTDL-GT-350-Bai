#include <iostream>
#include <vector>
#include <stack>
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

// Tim phan tu nho thu k bang duyet Inorder (LNR) dung stack, dung som khi du k buoc
bool kthSmallest(Node* root, int k, int& ans) {
    if (root == nullptr || k <= 0) {
        return false;
    }
    std::stack<Node*> st;
    Node* curr = root;
    int count = 0;

    while (curr != nullptr || !st.empty()) {
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        ++count;
        if (count == k) {
            ans = curr->data;
            return true;
        }
        curr = curr->right;
    }
    return false;
}

// Tim phan tu lon thu k bang duyet Reverse Inorder (RNL) dung stack
bool kthLargest(Node* root, int k, int& ans) {
    if (root == nullptr || k <= 0) {
        return false;
    }
    std::stack<Node*> st;
    Node* curr = root;
    int count = 0;

    while (curr != nullptr || !st.empty()) {
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->right;
        }
        curr = st.top();
        st.pop();
        ++count;
        if (count == k) {
            ans = curr->data;
            return true;
        }
        curr = curr->left;
    }
    return false;
}

void runCase(const char* label, Node* root, int k,
             bool expOk, int expSmall, int expLarge) {
    int outSmall = 0;
    int outLarge = 0;
    bool okS = kthSmallest(root, k, outSmall);
    bool okL = kthLargest(root, k, outLarge);

    std::cout << label << " - k=" << k << " | Output: ";
    if (okS && okL) {
        std::cout << "smallest=" << outSmall << ", largest=" << outLarge;
    } else {
        std::cout << "INVALID";
    }
    std::cout << " | Expected: ";
    if (expOk) {
        std::cout << "smallest=" << expSmall << ", largest=" << expLarge << "\n";
        assert(okS && okL && outSmall == expSmall && outLarge == expLarge);
    } else {
        std::cout << "INVALID\n";
        assert(!okS && !okL);
    }
}

int main() {
    // Test 1: BST day du voi nhieu gia tri k khac nhau
    {
        std::vector<int> keys = {15, 10, 20, 8, 12, 16, 25};
        // Thu tu tang dan: 8, 10, 12, 15, 16, 20, 25
        Node* root = buildBST(keys);

        runCase("Test 1a", root, 2, true, 10, 20);
        runCase("Test 1b", root, 1, true, 8, 25);
        runCase("Test 1c", root, 7, true, 25, 8);

        freeBST(root);
    }

    // Test 2: Truong hop bien (cay rong, 1 phan tu, k khong hop le)
    {
        Node* emptyRoot = nullptr;
        runCase("Test 2a (Empty)", emptyRoot, 1, false, 0, 0);

        Node* singleRoot = buildBST(std::vector<int>{42});
        runCase("Test 2b (Single k=1)", singleRoot, 1, true, 42, 42);
        runCase("Test 2c (Single k=2)", singleRoot, 2, false, 0, 0);
        runCase("Test 2d (k=0)", singleRoot, 0, false, 0, 0);
        freeBST(singleRoot);
    }

    // Test 3: BST lech va chua so am
    {
        std::vector<int> keys = {-5, -10, -3, -20, 0};
        // Thu tu tang dan: -20, -10, -5, -3, 0
        Node* root = buildBST(keys);

        runCase("Test 3a (Negatives)", root, 3, true, -5, -5);
        runCase("Test 3b (Negatives)", root, 2, true, -10, -3);

        freeBST(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <cassert>
#include <iostream>
#include <queue>
#include <string>

struct Node {
    int data;
    Node* left;
    Node* right;
    static int liveNodes;

    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {
        ++liveNodes;
    }

    ~Node() {
        --liveNodes;
    }
};

int Node::liveNodes = 0;

// Cach 1: Xoa cay nhi phan bang de quy (duyet Postorder: trai -> phai -> goc)
void deleteTreeRecursive(Node*& root, int& deletedCount) {
    if (root == nullptr) {
        return;
    }

    deleteTreeRecursive(root->left, deletedCount);
    deleteTreeRecursive(root->right, deletedCount);

    delete root;
    root = nullptr;
    ++deletedCount;
}

// Cach 2: Xoa cay nhi phan bang vong lap su dung Queue (BFS)
void deleteTreeIterative(Node*& root, int& deletedCount) {
    if (root == nullptr) {
        return;
    }

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        // Day cac nut con vao hang doi truoc khi giai phong nut cha
        if (curr->left != nullptr) {
            q.push(curr->left);
        }
        if (curr->right != nullptr) {
            q.push(curr->right);
        }

        delete curr;
        ++deletedCount;
    }

    // Dat con tro goc ve nullptr de tranh dangling pointer
    root = nullptr;
}

// Tao cay mau gom 7 nut de kiem thu
Node* buildSampleTree() {
    Node* root = new Node(15);
    root->left = new Node(10);
    root->right = new Node(20);
    root->left->left = new Node(8);
    root->left->right = new Node(12);
    root->right->left = new Node(16);
    root->right->right = new Node(25);
    return root;
}

void runTest(int testId, const std::string& desc, Node* tree, bool useIterative, int expectedDeleted) {
    int deletedCount = 0;
    if (useIterative) {
        deleteTreeIterative(tree, deletedCount);
    } else {
        deleteTreeRecursive(tree, deletedCount);
    }

    std::cout << "Test " << testId << "\n";
    std::cout << "Input: " << desc << "\n";
    std::cout << "Output: deleted=" << deletedCount
              << ", rootIsNull=" << (tree == nullptr ? "true" : "false")
              << ", liveNodes=" << Node::liveNodes << "\n";
    std::cout << "Expected: deleted=" << expectedDeleted
              << ", rootIsNull=true, liveNodes=0\n\n";

    assert(deletedCount == expectedDeleted);
    assert(tree == nullptr);
    assert(Node::liveNodes == 0);
}

int main() {
    // Test 1: Xoa cay 7 nut bang de quy
    Node* tree1 = buildSampleTree();
    runTest(1, "7-node binary tree (Recursive deletion)", tree1, false, 7);

    // Test 2: Xoa cay 7 nut bang vong lap Queue
    Node* tree2 = buildSampleTree();
    runTest(2, "7-node binary tree (Iterative Queue deletion)", tree2, true, 7);

    // Test 3: Truong hop bien - cay rong (ca 2 cach)
    Node* emptyTree1 = nullptr;
    runTest(3, "Empty tree (Recursive deletion)", emptyTree1, false, 0);

    Node* emptyTree2 = nullptr;
    runTest(4, "Empty tree (Iterative Queue deletion)", emptyTree2, true, 0);

    // Test 4: Cay chi co 1 nut goc
    Node* singleNodeTree = new Node(99);
    runTest(5, "Single node tree (Iterative Queue deletion)", singleNodeTree, true, 1);

    std::cout << "All tests passed!\n";
    return 0;
}

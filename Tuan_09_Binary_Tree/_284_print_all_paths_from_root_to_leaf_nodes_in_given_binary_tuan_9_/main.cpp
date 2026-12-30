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

// Quay lui (backtracking) thu thap tat ca duong di tu goc den nut la
void collectPathsHelper(Node* root,
                        std::vector<int>& currentPath,
                        std::vector<std::vector<int> >& allPaths) {
    if (root == nullptr) {
        return;
    }

    currentPath.push_back(root->data);

    // Neu la nut la (khong co con trai va con phai), luu lai duong di hien tai
    if (root->left == nullptr && root->right == nullptr) {
        allPaths.push_back(currentPath);
    } else {
        collectPathsHelper(root->left, currentPath, allPaths);
        collectPathsHelper(root->right, currentPath, allPaths);
    }

    // Quay lui: loai bo nut hien tai truoc khi quay ve nut cha
    currentPath.pop_back();
}

std::vector<std::vector<int> > getAllRootToLeafPaths(Node* root) {
    std::vector<std::vector<int> > allPaths;
    std::vector<int> currentPath;
    collectPathsHelper(root, currentPath, allPaths);
    return allPaths;
}

void printPaths(const std::vector<std::vector<int> >& paths) {
    std::cout << "[";
    for (size_t i = 0; i < paths.size(); ++i) {
        for (size_t j = 0; j < paths[i].size(); ++j) {
            std::cout << paths[i][j];
            if (j + 1 < paths[i].size()) {
                std::cout << "->";
            }
        }
        if (i + 1 < paths.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan co ban nhieu nut la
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

    std::vector<std::vector<int> > out1 = getAllRootToLeafPaths(root1);
    std::vector<std::vector<int> > exp1;
    exp1.push_back(std::vector<int>{1, 2, 4});
    exp1.push_back(std::vector<int>{1, 2, 5});
    exp1.push_back(std::vector<int>{1, 3, 6, 8});
    exp1.push_back(std::vector<int>{1, 3, 7});

    std::cout << "Test 1 (Basic tree with 4 leaf nodes)\n";
    std::cout << "Input: 8-node tree [1..8]\n";
    std::cout << "Output: ";
    printPaths(out1);
    std::cout << "\nExpected: ";
    printPaths(exp1);
    std::cout << "\n\n";
    assert(out1 == exp1);
    freeTree(root1);

    // Test 2: Truong hop bien - cay rong va cay 1 nut
    Node* emptyTree = nullptr;
    std::vector<std::vector<int> > out2Empty = getAllRootToLeafPaths(emptyTree);
    std::vector<std::vector<int> > exp2Empty;

    Node* singleTree = new Node(42);
    std::vector<std::vector<int> > out2Single = getAllRootToLeafPaths(singleTree);
    std::vector<std::vector<int> > exp2Single;
    exp2Single.push_back(std::vector<int>{42});

    std::cout << "Test 2 (Edge cases: empty tree & single node)\n";
    std::cout << "Input: empty tree, single node [42]\n";
    std::cout << "Output: ";
    printPaths(out2Empty);
    std::cout << ", ";
    printPaths(out2Single);
    std::cout << "\nExpected: [], [42]\n\n";
    assert(out2Empty == exp2Empty);
    assert(out2Single == exp2Single);
    freeTree(singleTree);

    // Test 3: Truong hop dac biet - cay lech co nut chi co 1 con va gia tri am/trung
    //       -3
    //         \
    //          5
    //         /
    //       -3
    Node* root3 = new Node(-3);
    root3->right = new Node(5);
    root3->right->left = new Node(-3);

    std::vector<std::vector<int> > out3 = getAllRootToLeafPaths(root3);
    std::vector<std::vector<int> > exp3;
    exp3.push_back(std::vector<int>{-3, 5, -3});

    std::cout << "Test 3 (Special: skewed chain with negative/duplicate values)\n";
    std::cout << "Input: skewed tree -3 -> right(5) -> left(-3)\n";
    std::cout << "Output: ";
    printPaths(out3);
    std::cout << "\nExpected: ";
    printPaths(exp3);
    std::cout << "\n\n";
    assert(out3 == exp3);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

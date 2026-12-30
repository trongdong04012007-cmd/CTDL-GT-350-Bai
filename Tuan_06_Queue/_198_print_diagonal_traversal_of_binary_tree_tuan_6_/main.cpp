#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void deleteTree(Node* root) {
    if (root == nullptr) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Duyet duong cheo (Diagonal Traversal) bang hang doi:
// Di theo con phai giu nguyen duong cheo; con trai duoc day vao queue cho duong cheo tiep theo.
std::vector<std::vector<int> > diagonalTraversal(Node* root) {
    std::vector<std::vector<int> > result;
    if (root == nullptr) return result;

    std::queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int sz = (int)q.size();
        std::vector<int> diag;

        for (int i = 0; i < sz; ++i) {
            Node* curr = q.front();
            q.pop();

            // Lan theo chuoi con phai tren cung mot duong cheo
            while (curr != nullptr) {
                diag.push_back(curr->val);
                if (curr->left != nullptr) {
                    q.push(curr->left);
                }
                curr = curr->right;
            }
        }

        result.push_back(diag);
    }

    return result;
}

void printDiagonals(const std::vector<std::vector<int> >& diags) {
    std::cout << "[";
    for (size_t i = 0; i < diags.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "[";
        for (size_t j = 0; j < diags[i].size(); ++j) {
            if (j > 0) std::cout << ", ";
            std::cout << diags[i][j];
        }
        std::cout << "]";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan chuan voi 3 duong cheo
    //          1
    //        /   \
    //       2     3
    //      /     / \
    //     4     5   6
    //          / \
    //         7   8
    Node* t1 = new Node(1);
    t1->left = new Node(2);
    t1->right = new Node(3);
    t1->left->left = new Node(4);
    t1->right->left = new Node(5);
    t1->right->right = new Node(6);
    t1->right->left->left = new Node(7);
    t1->right->left->right = new Node(8);

    std::vector<std::vector<int> > out1 = diagonalTraversal(t1);
    std::vector<std::vector<int> > exp1 = {{1, 3, 6}, {2, 5, 8}, {4, 7}};
    std::cout << "Test 1 | Input: Tree [1,2,3,4,null,5,6,null,null,7,8] | Output: ";
    printDiagonals(out1);
    std::cout << " | Expected: ";
    printDiagonals(exp1);
    std::cout << "\n";
    assert(out1 == exp1);
    deleteTree(t1);

    // Test 2: Cay rong va cay 1 nut
    std::vector<std::vector<int> > out2a = diagonalTraversal(nullptr);
    std::vector<std::vector<int> > exp2a;
    std::cout << "Test 2a | Input: Empty tree [] | Output: ";
    printDiagonals(out2a);
    std::cout << " | Expected: ";
    printDiagonals(exp2a);
    std::cout << "\n";
    assert(out2a == exp2a);

    Node* t2Single = new Node(5);
    std::vector<std::vector<int> > out2b = diagonalTraversal(t2Single);
    std::vector<std::vector<int> > exp2b = {{5}};
    std::cout << "Test 2b | Input: Single node [5] | Output: ";
    printDiagonals(out2b);
    std::cout << " | Expected: ";
    printDiagonals(exp2b);
    std::cout << "\n";
    assert(out2b == exp2b);
    deleteTree(t2Single);

    // Test 3: Cay lech trai gom cac so am (moi nut nam tren 1 duong cheo rieng)
    //     -1
    //    /
    //  -2
    //  /
    // -3
    Node* t3 = new Node(-1);
    t3->left = new Node(-2);
    t3->left->left = new Node(-3);

    std::vector<std::vector<int> > out3 = diagonalTraversal(t3);
    std::vector<std::vector<int> > exp3 = {{-1}, {-2}, {-3}};
    std::cout << "Test 3 | Input: Left-skewed tree [-1,-2,null,-3] | Output: ";
    printDiagonals(out3);
    std::cout << " | Expected: ";
    printDiagonals(exp3);
    std::cout << "\n";
    assert(out3 == exp3);
    deleteTree(t3);

    std::cout << "All tests passed!\n";
    return 0;
}

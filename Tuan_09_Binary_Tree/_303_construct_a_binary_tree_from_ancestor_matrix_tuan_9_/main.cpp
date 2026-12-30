#include <iostream>
#include <vector>
#include <map>
#include <cassert>

// Cau truc mot nut cua cay nhi phan
struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// Xay dung cay nhi phan tu ma tran to tien N x N
Node* constructTreeFromAncestorMatrix(const std::vector<std::vector<int> >& mat) {
    int n = static_cast<int>(mat.size());
    if (n == 0) return nullptr;

    // Dem so luong hau due cua moi nut (tong hang i)
    // Dung multimap de tu dong sap xep cac nut theo so hau due tang dan
    std::multimap<int, int> descCountToNode;
    for (int i = 0; i < n; ++i) {
        int sum = 0;
        for (int j = 0; j < n; ++j) {
            sum += mat[i][j];
        }
        descCountToNode.insert(std::make_pair(sum, i));
    }

    std::vector<Node*> nodes(n, nullptr);
    std::vector<bool> hasParent(n, false);
    Node* root = nullptr;

    // Duyet tu nut co it hau due nhat (la) den nut goc
    for (std::multimap<int, int>::const_iterator it = descCountToNode.begin();
         it != descCountToNode.end(); ++it) {
        int descCount = it->first;
        int u = it->second;

        nodes[u] = new Node(u);
        root = nodes[u];

        // Neu u khong phai nut la, tim toi da 2 con truc tiep chua co cha
        if (descCount != 0) {
            for (int v = 0; v < n; ++v) {
                if (mat[u][v] == 1 && !hasParent[v]) {
                    if (nodes[u]->left == nullptr) {
                        nodes[u]->left = nodes[v];
                    } else if (nodes[u]->right == nullptr) {
                        nodes[u]->right = nodes[v];
                    }
                    hasParent[v] = true;
                }
            }
        }
    }

    return root;
}

// Thu thap tat ca to tien cua duong di hien tai de tai tao ma tran to tien kiem chung
void fillAncestorMatrix(Node* node, std::vector<int>& ancestors,
                        std::vector<std::vector<int> >& outMat, std::vector<bool>& visited) {
    if (!node) return;
    visited[node->data] = true;
    for (size_t i = 0; i < ancestors.size(); ++i) {
        outMat[ancestors[i]][node->data] = 1;
    }
    ancestors.push_back(node->data);
    fillAncestorMatrix(node->left, ancestors, outMat, visited);
    fillAncestorMatrix(node->right, ancestors, outMat, visited);
    ancestors.pop_back();
}

void inorder(Node* root, std::vector<int>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->data);
    inorder(root->right, out);
}

void printMatrix(const std::vector<std::vector<int> >& mat) {
    for (size_t i = 0; i < mat.size(); ++i) {
        std::cout << "  [";
        for (size_t j = 0; j < mat[i].size(); ++j) {
            std::cout << mat[i][j] << (j + 1 < mat[i].size() ? " " : "");
        }
        std::cout << "]\n";
    }
}

void runTest(int testId, const std::vector<std::vector<int> >& mat, int expectedRoot) {
    std::cout << "Test " << testId << ":\n";
    std::cout << "Input ancestor matrix (" << mat.size() << "x" << mat.size() << "):\n";
    printMatrix(mat);

    Node* root = constructTreeFromAncestorMatrix(mat);
    int n = static_cast<int>(mat.size());

    if (n == 0) {
        assert(root == nullptr);
        std::cout << "Output: Empty tree (nullptr)\n";
        std::cout << "Expected: Empty tree (nullptr)\n\n";
        return;
    }

    assert(root != nullptr);
    assert(root->data == expectedRoot);

    std::vector<std::vector<int> > reconstructed(n, std::vector<int>(n, 0));
    std::vector<int> ancestors;
    std::vector<bool> visited(n, false);
    fillAncestorMatrix(root, ancestors, reconstructed, visited);

    for (int i = 0; i < n; ++i) {
        assert(visited[i]);
    }
    assert(reconstructed == mat);

    std::vector<int> inOrderSeq;
    inorder(root, inOrderSeq);

    std::cout << "Output root: " << root->data << ", Inorder: [";
    for (size_t i = 0; i < inOrderSeq.size(); ++i) {
        std::cout << inOrderSeq[i] << (i + 1 < inOrderSeq.size() ? ", " : "");
    }
    std::cout << "]\n";
    std::cout << "Expected: Valid tree with root " << expectedRoot
              << " matching input ancestor matrix\n\n";

    deleteTree(root);
}

int main() {
    // Test 1: Cay 6 nut chuan (root = 5)
    std::vector<std::vector<int> > mat1(6, std::vector<int>(6, 0));
    mat1[1][0] = 1;
    mat1[2][0] = 1; mat1[2][1] = 1; mat1[2][3] = 1; mat1[2][4] = 1;
    mat1[4][3] = 1;
    mat1[5][0] = 1; mat1[5][1] = 1; mat1[5][2] = 1; mat1[5][3] = 1; mat1[5][4] = 1;
    runTest(1, mat1, 5);

    // Test 2: Cay 1 nut (truong hop bien)
    std::vector<std::vector<int> > mat2(1, std::vector<int>(1, 0));
    runTest(2, mat2, 0);

    // Test 3: Cay lech phai 4 nut (0 -> 1 -> 2 -> 3)
    std::vector<std::vector<int> > mat3(4, std::vector<int>(4, 0));
    mat3[0][1] = 1; mat3[0][2] = 1; mat3[0][3] = 1;
    mat3[1][2] = 1; mat3[1][3] = 1;
    mat3[2][3] = 1;
    runTest(3, mat3, 0);

    // Test 4: Ma tran rong
    std::vector<std::vector<int> > mat4;
    runTest(4, mat4, -1);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

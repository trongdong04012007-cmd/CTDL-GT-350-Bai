#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Node {
    int val;
    Node* left;
    Node* right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Xay dung cay nhi phan tu mang parent: parent[i] la cha cua nut i (-1 la nut goc)
Node* buildTreeFromParentArray(const std::vector<int>& parent) {
    int n = static_cast<int>(parent.size());
    if (n == 0) return nullptr;

    // Tao truoc tat ca n nut tu 0 den n - 1
    std::vector<Node*> nodes(n, nullptr);
    for (int i = 0; i < n; ++i) {
        nodes[i] = new Node(i);
    }

    Node* root = nullptr;
    for (int i = 0; i < n; ++i) {
        if (parent[i] == -1) {
            root = nodes[i];
        } else {
            Node* p = nodes[parent[i]];
            // Gan vao con trai truoc, neu da co con trai thi gan vao con phai
            if (!p->left) {
                p->left = nodes[i];
            } else {
                p->right = nodes[i];
            }
        }
    }
    return root;
}

void inorder(const Node* root, std::vector<int>& out) {
    if (!root) return;
    inorder(root->left, out);
    out.push_back(root->val);
    inorder(root->right, out);
}

void preorder(const Node* root, std::vector<int>& out) {
    if (!root) return;
    out.push_back(root->val);
    preorder(root->left, out);
    preorder(root->right, out);
}

// Kiem tra tinh dung dan: moi nut trong cay deu co dung cha nhu mang parent
void verifyParentLinks(const Node* node, int expectedParent, const std::vector<int>& parent, int& visitedCount) {
    if (!node) return;
    assert(parent[node->val] == expectedParent);
    ++visitedCount;
    verifyParentLinks(node->left, node->val, parent, visitedCount);
    verifyParentLinks(node->right, node->val, parent, visitedCount);
}

std::string vecToStr(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) oss << ", ";
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Mang parent chuan {-1, 0, 0, 1, 1, 3, 5}
    //        0
    //       / \
    //      1   2
    //     / \
    //    3   4
    //   /
    //  5
    // /
    // 6
    {
        std::vector<int> parent = {-1, 0, 0, 1, 1, 3, 5};
        Node* root = buildTreeFromParentArray(parent);

        std::vector<int> inOrder, preOrder;
        inorder(root, inOrder);
        preorder(root, preOrder);

        std::vector<int> expectedIn = {6, 5, 3, 1, 4, 0, 2};
        std::vector<int> expectedPre = {0, 1, 3, 5, 6, 4, 2};

        int visited = 0;
        verifyParentLinks(root, -1, parent, visited);
        assert(visited == static_cast<int>(parent.size()));
        assert(inOrder == expectedIn);
        assert(preOrder == expectedPre);

        std::cout << "Test 1:\n";
        std::cout << "  Input: parent = " << vecToStr(parent) << "\n";
        std::cout << "  Output Inorder: " << vecToStr(inOrder)
                  << ", Preorder: " << vecToStr(preOrder) << "\n";
        std::cout << "  Expected Inorder: " << vecToStr(expectedIn)
                  << ", Preorder: " << vecToStr(expectedPre) << "\n";

        freeTree(root);
    }

    // Test 2: Mang rong va mang 1 phan tu {-1}
    {
        std::vector<int> emptyParent;
        Node* emptyRoot = buildTreeFromParentArray(emptyParent);
        assert(emptyRoot == nullptr);

        std::vector<int> singleParent = {-1};
        Node* singleRoot = buildTreeFromParentArray(singleParent);
        assert(singleRoot && singleRoot->val == 0 && !singleRoot->left && !singleRoot->right);

        std::cout << "Test 2:\n";
        std::cout << "  Input: parent = [] and parent = [-1]\n";
        std::cout << "  Output: Empty=null, Single root=" << singleRoot->val << "\n";
        std::cout << "  Expected: Empty=null, Single root=0\n";

        freeTree(singleRoot);
    }

    // Test 3: Goc khong nam o chi so 0 (cay lech nguoc chi so: {1, 2, 3, -1})
    {
        std::vector<int> parent = {1, 2, 3, -1};
        Node* root = buildTreeFromParentArray(parent);

        std::vector<int> preOrder;
        preorder(root, preOrder);
        std::vector<int> expectedPre = {3, 2, 1, 0};

        int visited = 0;
        verifyParentLinks(root, -1, parent, visited);
        assert(visited == 4);
        assert(preOrder == expectedPre);

        std::cout << "Test 3:\n";
        std::cout << "  Input: parent = " << vecToStr(parent) << "\n";
        std::cout << "  Output Preorder: " << vecToStr(preOrder) << "\n";
        std::cout << "  Expected Preorder: " << vecToStr(expectedPre) << "\n";

        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

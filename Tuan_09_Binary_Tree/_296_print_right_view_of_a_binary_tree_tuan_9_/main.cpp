#include <cassert>
#include <iostream>
#include <queue>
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

// Tim goc nhin ben phai (Right View) cua cay nhi phan bang duyet BFS theo tung muc
std::vector<int> rightView(const Node* root) {
    std::vector<int> view;
    if (!root) return view;

    std::queue<const Node*> q;
    q.push(root);

    while (!q.empty()) {
        size_t levelSize = q.size();
        for (size_t i = 0; i < levelSize; ++i) {
            const Node* curr = q.front();
            q.pop();

            // Nut cuoi cung o moi muc chinh la nut nhin thay tu phia ben phai
            if (i + 1 == levelSize) {
                view.push_back(curr->val);
            }
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
    }
    return view;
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
    // Test 1: Cay nhi phan co nhanh trai sau hon nhanh phai
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    //  /
    // 6
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->left->left->left = new Node(6);

        std::vector<int> out = rightView(root);
        std::vector<int> expected = {1, 3, 5, 6};

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree [1, 2, 3, 4, 5, null, null, 6]\n";
        std::cout << "  Output: " << vecToStr(out) << "\n";
        std::cout << "  Expected: " << vecToStr(expected) << "\n";
        assert(out == expected);

        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        std::vector<int> emptyOut = rightView(nullptr);
        std::vector<int> emptyExpected;
        assert(emptyOut == emptyExpected);

        Node* single = new Node(42);
        std::vector<int> singleOut = rightView(single);
        std::vector<int> singleExpected = {42};
        assert(singleOut == singleExpected);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [42]\n";
        std::cout << "  Output: Empty=" << vecToStr(emptyOut)
                  << ", Single=" << vecToStr(singleOut) << "\n";
        std::cout << "  Expected: Empty=[], Single=[42]\n";

        freeTree(single);
    }

    // Test 3: Cay lech trai va cay co gia tri am/trung lap
    {
        Node* leftSkewed = new Node(-1);
        leftSkewed->left = new Node(-2);
        leftSkewed->left->left = new Node(-2);
        leftSkewed->left->left->right = new Node(-5);

        std::vector<int> out = rightView(leftSkewed);
        std::vector<int> expected = {-1, -2, -2, -5};

        std::cout << "Test 3:\n";
        std::cout << "  Input: Left-skewed tree with negative/duplicate values [-1, -2, -2, -5]\n";
        std::cout << "  Output: " << vecToStr(out) << "\n";
        std::cout << "  Expected: " << vecToStr(expected) << "\n";
        assert(out == expected);

        freeTree(leftSkewed);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

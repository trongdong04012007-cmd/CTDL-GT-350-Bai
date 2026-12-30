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

// Duyet DFS luu duong di tu goc den nut hien tai va danh dau cac nut da ghi nhan
void dfsFromLeaf(const Node* node, int k,
                 std::vector<const Node*>& path,
                 std::vector<bool>& visited,
                 std::vector<int>& result) {
    if (!node) return;

    path.push_back(node);
    visited.push_back(false);

    if (!node->left && !node->right) {
        // Tai nut la, to tien cach k buoc nam o vi tri (path.size() - 1 - k)
        int idx = static_cast<int>(path.size()) - 1 - k;
        if (idx >= 0 && !visited[idx]) {
            result.push_back(path[idx]->val);
            visited[idx] = true;
        }
    } else {
        dfsFromLeaf(node->left, k, path, visited, result);
        dfsFromLeaf(node->right, k, path, visited, result);
    }

    path.pop_back();
    visited.pop_back();
}

// Tim tat ca cac nut cach it nhat mot nut la dung k canh
std::vector<int> nodesAtDistanceKFromLeaves(const Node* root, int k) {
    std::vector<int> result;
    if (!root || k < 0) return result;

    std::vector<const Node*> path;
    std::vector<bool> visited;
    dfsFromLeaf(root, k, path, visited, result);
    return result;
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
    // Test 1: Cay chuan voi nhieu nut la o cac do sau khac nhau
    //         1
    //       /   \
    //      2     3
    //     / \   / \
    //    4   5 6   7
    //           \
    //            8
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->left = new Node(6);
        root->right->right = new Node(7);
        root->right->left->right = new Node(8);

        std::vector<int> outK1 = nodesAtDistanceKFromLeaves(root, 1);
        std::vector<int> expectedK1 = {2, 6, 3};
        assert(outK1 == expectedK1);

        std::vector<int> outK2 = nodesAtDistanceKFromLeaves(root, 2);
        std::vector<int> expectedK2 = {1, 3};
        assert(outK2 == expectedK2);

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree [1..8], k = 1 and k = 2\n";
        std::cout << "  Output k=1: " << vecToStr(outK1) << ", k=2: " << vecToStr(outK2) << "\n";
        std::cout << "  Expected k=1: " << vecToStr(expectedK1) << ", k=2: " << vecToStr(expectedK2) << "\n";

        freeTree(root);
    }

    // Test 2: Cay rong, k = 0 (tra ve tat ca nut la), va k lon hon chieu cao cay
    {
        std::vector<int> emptyOut = nodesAtDistanceKFromLeaves(nullptr, 1);
        assert(emptyOut.empty());

        Node* root = new Node(10);
        root->left = new Node(20);
        root->right = new Node(30);
        root->left->left = new Node(40);

        std::vector<int> outK0 = nodesAtDistanceKFromLeaves(root, 0);
        std::vector<int> expectedK0 = {40, 30};
        assert(outK0 == expectedK0);

        std::vector<int> outLargeK = nodesAtDistanceKFromLeaves(root, 5);
        assert(outLargeK.empty());

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree & tree [10,20,30,40] with k = 0 and k = 5\n";
        std::cout << "  Output k=0: " << vecToStr(outK0) << ", k=5: " << vecToStr(outLargeK) << "\n";
        std::cout << "  Expected k=0: " << vecToStr(expectedK0) << ", k=5: []\n";

        freeTree(root);
    }

    // Test 3: Cay lech 1 nhanh va cay 1 nut voi k = 0, k = 1
    {
        Node* single = new Node(-7);
        std::vector<int> singleK0 = nodesAtDistanceKFromLeaves(single, 0);
        std::vector<int> singleK1 = nodesAtDistanceKFromLeaves(single, 1);
        assert(singleK0 == std::vector<int>({-7}));
        assert(singleK1.empty());

        Node* skewed = new Node(1);
        skewed->right = new Node(2);
        skewed->right->left = new Node(3);
        skewed->right->left->right = new Node(4);

        std::vector<int> skewedK2 = nodesAtDistanceKFromLeaves(skewed, 2);
        std::vector<int> expectedSkewedK2 = {2};
        assert(skewedK2 == expectedSkewedK2);

        std::cout << "Test 3:\n";
        std::cout << "  Input: Single node [-7] and skewed 4-node chain [1,2,3,4] with k = 2\n";
        std::cout << "  Output: Single(k=0)=" << vecToStr(singleK0)
                  << ", Skewed(k=2)=" << vecToStr(skewedK2) << "\n";
        std::cout << "  Expected: Single(k=0)=[-7], Skewed(k=2)=[2]\n";

        freeTree(single);
        freeTree(skewed);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

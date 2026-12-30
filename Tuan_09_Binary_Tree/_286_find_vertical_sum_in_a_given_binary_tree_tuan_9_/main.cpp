#include <cassert>
#include <iostream>
#include <map>
#include <utility>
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

// Duyet DFS va cong don gia tri cac nut co cung khoang cach ngang (hd)
// Goc co hd = 0, con trai co hd - 1, con phai co hd + 1
void verticalSumHelper(Node* root, int hd, std::map<int, long long>& colSums) {
    if (root == nullptr) {
        return;
    }
    colSums[hd] += root->data;
    verticalSumHelper(root->left, hd - 1, colSums);
    verticalSumHelper(root->right, hd + 1, colSums);
}

// Tra ve danh sach cap (cot hd, tong gia tri) theo thu tu tu trai sang phai
std::vector<std::pair<int, long long> > findVerticalSum(Node* root) {
    std::map<int, long long> colSums;
    verticalSumHelper(root, 0, colSums);

    std::vector<std::pair<int, long long> > result;
    result.reserve(colSums.size());
    for (std::map<int, long long>::const_iterator it = colSums.begin();
         it != colSums.end(); ++it) {
        result.push_back(*it);
    }
    return result;
}

void printVerticalSums(const std::vector<std::pair<int, long long> >& sums) {
    std::cout << "[";
    for (size_t i = 0; i < sums.size(); ++i) {
        std::cout << "(hd=" << sums[i].first << ": " << sums[i].second << ")";
        if (i + 1 < sums.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan co ban 7 nut
    //         1 (hd=0)
    //       /   \
    //   2(-1)   3(+1)
    //   /   \   /   \
    // 4(-2) 5(0) 6(0) 7(+2)
    Node* root1 = new Node(1);
    root1->left = new Node(2);
    root1->right = new Node(3);
    root1->left->left = new Node(4);
    root1->left->right = new Node(5);
    root1->right->left = new Node(6);
    root1->right->right = new Node(7);

    std::vector<std::pair<int, long long> > out1 = findVerticalSum(root1);
    std::vector<std::pair<int, long long> > exp1;
    exp1.push_back(std::make_pair(-2, 4LL));
    exp1.push_back(std::make_pair(-1, 2LL));
    exp1.push_back(std::make_pair(0, 12LL)); // 1 + 5 + 6 = 12
    exp1.push_back(std::make_pair(1, 3LL));
    exp1.push_back(std::make_pair(2, 7LL));

    std::cout << "Test 1 (Basic 7-node tree)\n";
    std::cout << "Input: 7-node complete binary tree [1..7]\n";
    std::cout << "Output: ";
    printVerticalSums(out1);
    std::cout << "\nExpected: ";
    printVerticalSums(exp1);
    std::cout << "\n\n";
    assert(out1 == exp1);
    freeTree(root1);

    // Test 2: Truong hop bien - cay rong va cay 1 nut
    Node* emptyTree = nullptr;
    std::vector<std::pair<int, long long> > out2Empty = findVerticalSum(emptyTree);
    std::vector<std::pair<int, long long> > exp2Empty;

    Node* singleTree = new Node(99);
    std::vector<std::pair<int, long long> > out2Single = findVerticalSum(singleTree);
    std::vector<std::pair<int, long long> > exp2Single;
    exp2Single.push_back(std::make_pair(0, 99LL));

    std::cout << "Test 2 (Edge cases: empty tree & single node)\n";
    std::cout << "Input: empty tree, single node [99]\n";
    std::cout << "Output: ";
    printVerticalSums(out2Empty);
    std::cout << ", ";
    printVerticalSums(out2Single);
    std::cout << "\nExpected: [], [(hd=0: 99)]\n\n";
    assert(out2Empty == exp2Empty);
    assert(out2Single == exp2Single);
    freeTree(singleTree);

    // Test 3: Truong hop dac biet - gia tri am triet tieu va cay lech sau
    //         10 (0)
    //        /  \
    //     -4(-1) 8(+1)
    //      \     /
    //      -6(0) -4(0)  -> cot hd=0 co tong = 10 + (-6) + (-4) = 0
    //      /
    //    -1(-1)         -> cot hd=-1 co tong = -4 + (-1) = -5
    Node* root3 = new Node(10);
    root3->left = new Node(-4);
    root3->right = new Node(8);
    root3->left->right = new Node(-6);
    root3->right->left = new Node(-4);
    root3->left->right->left = new Node(-1);

    std::vector<std::pair<int, long long> > out3 = findVerticalSum(root3);
    std::vector<std::pair<int, long long> > exp3;
    exp3.push_back(std::make_pair(-1, -5LL));
    exp3.push_back(std::make_pair(0, 0LL));
    exp3.push_back(std::make_pair(1, 8LL));

    std::cout << "Test 3 (Special: negative values cancelling to zero on same column)\n";
    std::cout << "Input: tree with [10, -4, 8, -6, -4, -1]\n";
    std::cout << "Output: ";
    printVerticalSums(out3);
    std::cout << "\nExpected: ";
    printVerticalSums(exp3);
    std::cout << "\n\n";
    assert(out3 == exp3);
    freeTree(root3);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

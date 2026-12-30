#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <utility>
#include <vector>

struct Node {
    int data;
    Node* left;
    Node* right;
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

void freeTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Duyet cay theo chieu doc (Vertical Traversal) su dung BFS va map theo khoang cach ngang (hd)
std::vector<std::vector<int> > verticalOrderTraversal(Node* root) {
    std::vector<std::vector<int> > result;
    if (root == nullptr) {
        return result;
    }

    // map luu danh sach gia tri cac nut theo tung khoang cach ngang hd (tang dan tu trai sang phai)
    std::map<int, std::vector<int> > columns;
    // Hang doi BFS luu cap (con tro nut, khoang cach ngang hd)
    std::queue<std::pair<Node*, int> > q;
    q.push(std::make_pair(root, 0));

    while (!q.empty()) {
        std::pair<Node*, int> front = q.front();
        q.pop();

        Node* curr = front.first;
        int hd = front.second;

        // Them nut hien tai vao cot tuong ung (dam bao thu tu tu tren xuong duoi)
        columns[hd].push_back(curr->data);

        if (curr->left != nullptr) {
            q.push(std::make_pair(curr->left, hd - 1));
        }
        if (curr->right != nullptr) {
            q.push(std::make_pair(curr->right, hd + 1));
        }
    }

    for (std::map<int, std::vector<int> >::const_iterator it = columns.begin();
         it != columns.end(); ++it) {
        result.push_back(it->second);
    }
    return result;
}

void printColumns(const std::vector<std::vector<int> >& cols) {
    std::cout << "[";
    for (size_t i = 0; i < cols.size(); ++i) {
        std::cout << "[";
        for (size_t j = 0; j < cols[i].size(); ++j) {
            std::cout << cols[i][j];
            if (j + 1 < cols[i].size()) {
                std::cout << ", ";
            }
        }
        std::cout << "]";
        if (i + 1 < cols.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan chuan voi nhieu nhanh giao nhau cung khoang cach ngang
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->right->left = new Node(5);
        root->right->right = new Node(6);
        root->right->left->left = new Node(7);
        root->right->left->right = new Node(8);

        std::vector<std::vector<int> > out = verticalOrderTraversal(root);
        std::vector<std::vector<int> > expected;
        expected.push_back(std::vector<int>{2, 7});
        expected.push_back(std::vector<int>{1, 5});
        expected.push_back(std::vector<int>{3, 8});
        expected.push_back(std::vector<int>{6});

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [1, 2, 3, null, null, 5, 6, 7, 8]\n";
        std::cout << "Output: ";
        printColumns(out);
        std::cout << "\nExpected: ";
        printColumns(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    // Test 2: Cay rong va cay chi co 1 nut
    {
        Node* emptyRoot = nullptr;
        std::vector<std::vector<int> > outEmpty = verticalOrderTraversal(emptyRoot);
        std::vector<std::vector<int> > expectedEmpty;

        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\n";
        std::cout << "Output: ";
        printColumns(outEmpty);
        std::cout << "\nExpected: ";
        printColumns(expectedEmpty);
        std::cout << "\n\n";
        assert(outEmpty == expectedEmpty);

        Node* single = new Node(42);
        std::vector<std::vector<int> > outSingle = verticalOrderTraversal(single);
        std::vector<std::vector<int> > expectedSingle;
        expectedSingle.push_back(std::vector<int>{42});

        std::cout << "Test 2b (Single node)\n";
        std::cout << "Input: [42]\n";
        std::cout << "Output: ";
        printColumns(outSingle);
        std::cout << "\nExpected: ";
        printColumns(expectedSingle);
        std::cout << "\n\n";
        assert(outSingle == expectedSingle);
        freeTree(single);
    }

    // Test 3: Cay co gia tri am, trung lap va lech trai/phai
    {
        Node* root = new Node(-1);
        root->left = new Node(-2);
        root->left->left = new Node(-3);
        root->left->right = new Node(-2);
        root->right = new Node(4);
        root->right->left = new Node(0);

        std::vector<std::vector<int> > out = verticalOrderTraversal(root);
        std::vector<std::vector<int> > expected;
        expected.push_back(std::vector<int>{-3});
        expected.push_back(std::vector<int>{-2});
        expected.push_back(std::vector<int>{-1, -2, 0});
        expected.push_back(std::vector<int>{4});

        std::cout << "Test 3\n";
        std::cout << "Input: Tree [-1, -2, 4, -3, -2, 0]\n";
        std::cout << "Output: ";
        printColumns(out);
        std::cout << "\nExpected: ";
        printColumns(expected);
        std::cout << "\n\n";

        assert(out == expected);
        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

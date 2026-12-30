#include <cassert>
#include <iostream>
#include <vector>

struct Node {
    int data;
    Node* left;   // Dong vai tro prev sau khi chuyen doi
    Node* right;  // Dong vai tro next sau khi chuyen doi
    explicit Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// Giai phong danh sach lien ket doi (duyet theo con tro right)
void freeDLL(Node* head) {
    while (head != nullptr) {
        Node* next = head->right;
        delete head;
        head = next;
    }
}

// Chuyen doi tai cho theo thu tu duyet giua (Inorder): trai -> goc -> phai
void convertHelper(Node* root, Node*& head, Node*& prev) {
    if (root == nullptr) {
        return;
    }

    // Buoc 1: Chuyen doi cay con ben trai
    convertHelper(root->left, head, prev);

    // Buoc 2: Noi nut hien tai vao sau nut prev
    if (prev == nullptr) {
        head = root;
    } else {
        prev->right = root;
        root->left = prev;
    }
    prev = root;

    // Buoc 3: Chuyen doi cay con ben phai
    convertHelper(root->right, head, prev);
}

Node* binaryTreeToDLL(Node* root) {
    Node* head = nullptr;
    Node* prev = nullptr;
    convertHelper(root, head, prev);
    if (head != nullptr) {
        head->left = nullptr;
    }
    return head;
}

std::vector<int> collectForward(Node* head) {
    std::vector<int> res;
    Node* curr = head;
    while (curr != nullptr) {
        res.push_back(curr->data);
        curr = curr->right;
    }
    return res;
}

std::vector<int> collectBackward(Node* head) {
    std::vector<int> res;
    if (head == nullptr) {
        return res;
    }
    Node* tail = head;
    while (tail->right != nullptr) {
        tail = tail->right;
    }
    while (tail != nullptr) {
        res.push_back(tail->data);
        tail = tail->left;
    }
    return res;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << " <-> ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Cay nhi phan day du 7 nut
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->left = new Node(6);
        root->right->right = new Node(7);

        Node* head = binaryTreeToDLL(root);
        std::vector<int> forward = collectForward(head);
        std::vector<int> backward = collectBackward(head);
        std::vector<int> expectedForward = {4, 2, 5, 1, 6, 3, 7};
        std::vector<int> expectedBackward = {7, 3, 6, 1, 5, 2, 4};

        std::cout << "Test 1\n";
        std::cout << "Input: Tree [1, 2, 3, 4, 5, 6, 7]\n";
        std::cout << "Output (forward): ";
        printVector(forward);
        std::cout << "\nExpected (forward): ";
        printVector(expectedForward);
        std::cout << "\n\n";

        assert(forward == expectedForward);
        assert(backward == expectedBackward);
        freeDLL(head);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        Node* emptyHead = binaryTreeToDLL(nullptr);
        std::cout << "Test 2a (Empty tree)\n";
        std::cout << "Input: []\n";
        std::cout << "Output: []\nExpected: []\n\n";
        assert(emptyHead == nullptr);

        Node* single = new Node(99);
        Node* singleHead = binaryTreeToDLL(single);
        std::vector<int> forward = collectForward(singleHead);
        std::vector<int> expected = {99};

        std::cout << "Test 2b (Single node)\n";
        std::cout << "Input: [99]\n";
        std::cout << "Output: ";
        printVector(forward);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(singleHead != nullptr);
        assert(singleHead->left == nullptr && singleHead->right == nullptr);
        assert(forward == expected);
        freeDLL(singleHead);
    }

    // Test 3: Cay lech trai chua gia tri am
    {
        Node* root = new Node(-1);
        root->left = new Node(-2);
        root->left->left = new Node(-3);
        root->left->left->right = new Node(-4);

        Node* head = binaryTreeToDLL(root);
        std::vector<int> forward = collectForward(head);
        std::vector<int> backward = collectBackward(head);
        std::vector<int> expectedForward = {-3, -4, -2, -1};
        std::vector<int> expectedBackward = {-1, -2, -4, -3};

        std::cout << "Test 3\n";
        std::cout << "Input: Left-skewed tree (-1 -> -2 -> -3 -> right -4)\n";
        std::cout << "Output (forward): ";
        printVector(forward);
        std::cout << "\nExpected (forward): ";
        printVector(expectedForward);
        std::cout << "\n\n";

        assert(forward == expectedForward);
        assert(backward == expectedBackward);
        freeDLL(head);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

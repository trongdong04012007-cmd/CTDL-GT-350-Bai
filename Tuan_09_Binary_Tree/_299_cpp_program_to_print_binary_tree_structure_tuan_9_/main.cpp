#include <cassert>
#include <iostream>
#include <sstream>
#include <string>

struct Node {
    int val;
    Node* left;
    Node* right;
    explicit Node(int v) : val(v), left(nullptr), right(nullptr) {}
};

// Cau truc danh sach lien ket ngan tren stack de ve cac nhanh noi theo chieu doc
struct Trunk {
    Trunk* prev;
    std::string str;
    Trunk(Trunk* p, const std::string& s) : prev(p), str(s) {}
};

// Giai phong bo nho cay
void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

void showTrunks(const Trunk* p, std::ostringstream& oss) {
    if (!p) return;
    showTrunks(p->prev, oss);
    oss << p->str;
}

// Duyet nguoc In-order (Right -> Root -> Left) de in cau truc cay theo chieu ngang
void printTreeHelper(const Node* root, Trunk* prev, bool isRight, std::ostringstream& oss) {
    if (!root) return;

    std::string prevStr = "    ";
    Trunk trunk(prev, prevStr);

    printTreeHelper(root->right, &trunk, true, oss);

    if (!prev) {
        trunk.str = "---";
    } else if (isRight) {
        trunk.str = ".---";
        prevStr = "   |";
    } else {
        trunk.str = "`---";
        prev->str = prevStr;
    }

    showTrunks(&trunk, oss);
    oss << " " << root->val << "\n";

    if (prev) {
        prev->str = prevStr;
    }
    trunk.str = "   |";

    printTreeHelper(root->left, &trunk, false, oss);
}

std::string renderBinaryTree(const Node* root) {
    if (!root) return "(empty tree)\n";
    std::ostringstream oss;
    printTreeHelper(root, nullptr, false, oss);
    return oss.str();
}

int main() {
    // Test 1: Cay nhi phan 6 nut voi ca nhanh trai va nhanh phai
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->right->left = new Node(5);
        root->right->right = new Node(6);

        std::string out = renderBinaryTree(root);
        std::string expected =
            "        .--- 6\n"
            "    .--- 3\n"
            "   |    `--- 5\n"
            "--- 1\n"
            "    `--- 2\n"
            "        `--- 4\n";

        std::cout << "Test 1:\n";
        std::cout << "  Input: Tree [1, 2, 3, 4, null, 5, 6]\n";
        std::cout << "  Output:\n" << out;
        std::cout << "  Expected:\n" << expected;
        assert(out == expected);

        freeTree(root);
    }

    // Test 2: Cay rong va cay 1 nut
    {
        std::string emptyOut = renderBinaryTree(nullptr);
        std::string emptyExpected = "(empty tree)\n";
        assert(emptyOut == emptyExpected);

        Node* single = new Node(7);
        std::string singleOut = renderBinaryTree(single);
        std::string singleExpected = "--- 7\n";
        assert(singleOut == singleExpected);

        std::cout << "Test 2:\n";
        std::cout << "  Input: Empty tree and single-node tree [7]\n";
        std::cout << "  Output Empty: " << emptyOut;
        std::cout << "  Output Single: " << singleOut;
        std::cout << "  Expected Empty: " << emptyExpected;
        std::cout << "  Expected Single: " << singleExpected;

        freeTree(single);
    }

    // Test 3: Cay co gia tri am, gia tri trung lap va con phai cua nhanh trai
    {
        Node* root = new Node(-1);
        root->left = new Node(-2);
        root->right = new Node(-2);
        root->left->right = new Node(-3);

        std::string out = renderBinaryTree(root);
        std::string expected =
            "    .--- -2\n"
            "--- -1\n"
            "   |    .--- -3\n"
            "    `--- -2\n";

        std::cout << "Test 3:\n";
        std::cout << "  Input: Tree [-1, -2, -2, null, -3]\n";
        std::cout << "  Output:\n" << out;
        std::cout << "  Expected:\n" << expected;
        assert(out == expected);

        freeTree(root);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

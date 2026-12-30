#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Nut trong cay nhi phan bieu dien cac to hop ky tu tao thanh
struct TreeNode {
    std::string word;
    TreeNode* left;
    TreeNode* right;

    explicit TreeNode(const std::string& w)
        : word(w), left(nullptr), right(nullptr) {}
};

// Giai phong bo nho cay nhi phan
void freeTree(TreeNode* root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Xay dung cay nhi phan quyet dinh va thu thap tat ca cac tu hop le o nut la
void buildCombinationTree(TreeNode* node, const std::vector<int>& digits,
                          int index, std::vector<std::string>& result) {
    if (node == nullptr) {
        return;
    }

    int n = static_cast<int>(digits.size());
    // Neu da xet het mang chu so thi nut hien tai la nut la hop le
    if (index == n) {
        if (!node->word.empty()) {
            result.push_back(node->word);
        }
        return;
    }

    // Nhanh trai: lay 1 chu so digits[index] (hop le khi nam trong [1, 9])
    if (digits[index] >= 1 && digits[index] <= 9) {
        char ch1 = static_cast<char>('A' + digits[index] - 1);
        node->left = new TreeNode(node->word + ch1);
        buildCombinationTree(node->left, digits, index + 1, result);
    }

    // Nhanh phai: ghep 2 chu so digits[index] va digits[index + 1] (hop le khi nam trong [10, 26])
    if (index + 1 < n && digits[index] >= 1 && digits[index] <= 2 &&
        digits[index + 1] >= 0 && digits[index + 1] <= 9) {
        int twoDigits = digits[index] * 10 + digits[index + 1];
        if (twoDigits >= 10 && twoDigits <= 26) {
            char ch2 = static_cast<char>('A' + twoDigits - 1);
            node->right = new TreeNode(node->word + ch2);
            buildCombinationTree(node->right, digits, index + 2, result);
        }
    }
}

std::vector<std::string> findWordCombinations(const std::vector<int>& digits) {
    std::vector<std::string> result;
    if (digits.empty()) {
        return result;
    }

    TreeNode* root = new TreeNode("");
    buildCombinationTree(root, digits, 0, result);
    freeTree(root);
    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void printStrings(const std::vector<std::string>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "\"" << v[i] << "\"";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban {1, 2, 2}
    {
        std::vector<int> input = {1, 2, 2};
        std::vector<std::string> expected = {"ABB", "AV", "LB"};
        std::vector<std::string> output = findWordCombinations(input);

        std::cout << "Test 1\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printStrings(output);
        std::cout << "\nExpected: ";
        printStrings(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Mang 4 phan tu {1, 2, 2, 1}
    {
        std::vector<int> input = {1, 2, 2, 1};
        std::vector<std::string> expected = {"ABBA", "ABU", "AVA", "LBA", "LU"};
        std::vector<std::string> output = findWordCombinations(input);

        std::cout << "Test 2\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printStrings(output);
        std::cout << "\nExpected: ";
        printStrings(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien chua so 0 va ghep vuot qua 26
    {
        std::vector<int> input = {1, 0, 2, 7};
        std::vector<std::string> expected = {"JBG"};
        std::vector<std::string> output = findWordCombinations(input);

        std::cout << "Test 3\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printStrings(output);
        std::cout << "\nExpected: ";
        printStrings(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 4: Truong hop mang rong
    {
        std::vector<int> input;
        std::vector<std::string> expected;
        std::vector<std::string> output = findWordCombinations(input);

        std::cout << "Test 4\nInput: ";
        printVector(input);
        std::cout << "\nOutput: ";
        printStrings(output);
        std::cout << "\nExpected: ";
        printStrings(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>

// Tach cac chu so cua mot so nguyen khong am va day vao mang ket qua theo thu tu tu trai sang phai
static void appendDigits(long long val, std::vector<int>& out) {
    if (val < 0) {
        // Ho tro truong hop tong am neu phat sinh: xu ly tri tuyet doi
        val = -val;
    }
    if (val == 0) {
        out.push_back(0);
        return;
    }
    size_t startPos = out.size();
    while (val > 0) {
        out.push_back(static_cast<int>(val % 10));
        val /= 10;
    }
    // Dao nguoc doan chu so vua them de dung thu tu hang cao -> hang don vi
    std::reverse(out.begin() + static_cast<std::vector<int>::difference_type>(startPos), out.end());
}

// Cong tung cap phan tu tuong ung cua hai mang va tach chu so vao mang moi
std::vector<int> addTwoArraysIntoNew(const std::vector<int>& a, const std::vector<int>& b) {
    std::vector<int> result;
    size_t m = a.size();
    size_t n = b.size();
    size_t minLen = (m < n) ? m : n;

    // Cong cac cap phan tu co cung chi so trong pham vi mang ngan hon
    for (size_t i = 0; i < minLen; ++i) {
        long long sum = static_cast<long long>(a[i]) + static_cast<long long>(b[i]);
        appendDigits(sum, result);
    }

    // Xu ly cac phan tu con du cua mang a (neu a dai hon b)
    for (size_t i = minLen; i < m; ++i) {
        appendDigits(static_cast<long long>(a[i]), result);
    }

    // Xu ly cac phan tu con du cua mang b (neu b dai hon a)
    for (size_t i = minLen; i < n; ++i) {
        appendDigits(static_cast<long long>(b[i]), result);
    }

    return result;
}

static void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << arr[i];
    }
    std::cout << "]";
}

int main() {
    // Test 1: Hai mang co do dai khac nhau va tong co nhieu chu so
    {
        std::vector<int> a = {23, 5, 2, 7, 87};
        std::vector<int> b = {4, 67, 2, 8};
        std::vector<int> expected = {2, 7, 7, 2, 4, 1, 5, 8, 7};
        std::vector<int> output = addTwoArraysIntoNew(a, b);

        std::cout << "Test 1 | Input: a=";
        printArray(a);
        std::cout << ", b=";
        printArray(b);
        std::cout << " | Output: ";
        printArray(output);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 2: Mot mang rong va mang kia co chua so 0
    {
        std::vector<int> a = {};
        std::vector<int> b = {0, 105, 9};
        std::vector<int> expected = {0, 1, 0, 5, 9};
        std::vector<int> output = addTwoArraysIntoNew(a, b);

        std::cout << "Test 2 | Input: a=";
        printArray(a);
        std::cout << ", b=";
        printArray(b);
        std::cout << " | Output: ";
        printArray(output);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 3: Hai mang rong
    {
        std::vector<int> a = {};
        std::vector<int> b = {};
        std::vector<int> expected = {};
        std::vector<int> output = addTwoArraysIntoNew(a, b);

        std::cout << "Test 3 | Input: a=";
        printArray(a);
        std::cout << ", b=";
        printArray(b);
        std::cout << " | Output: ";
        printArray(output);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    // Test 4: Mang b dai hon mang a va tong tao ra so 0, 100
    {
        std::vector<int> a = {0, 99};
        std::vector<int> b = {0, 1, 42, 5};
        std::vector<int> expected = {0, 1, 0, 0, 4, 2, 5};
        std::vector<int> output = addTwoArraysIntoNew(a, b);

        std::cout << "Test 4 | Input: a=";
        printArray(a);
        std::cout << ", b=";
        printArray(b);
        std::cout << " | Output: ";
        printArray(output);
        std::cout << " | Expected: ";
        printArray(expected);
        std::cout << "\n";

        assert(output == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

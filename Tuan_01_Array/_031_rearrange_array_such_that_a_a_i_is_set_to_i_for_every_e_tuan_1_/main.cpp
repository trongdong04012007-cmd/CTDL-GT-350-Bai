#include <cassert>
#include <iostream>
#include <vector>

// Bien doi tai cho mang hoan vi A[0..n-1] sao cho A[A[i]] = i voi moi i
void rearrangeArray(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return;
    }

    // Dung ky thuat theo dau chu trinh hoan vi va danh dau gia tri moi bang so am -(val + 1)
    for (int i = 0; i < n; ++i) {
        if (arr[i] < 0) {
            continue;
        }

        int val = i;
        int nextIdx = arr[i];

        while (arr[nextIdx] >= 0) {
            int temp = arr[nextIdx];
            arr[nextIdx] = -(val + 1);
            val = nextIdx;
            nextIdx = temp;
        }
    }

    // Khoi phuc gia tri duong ban dau cua ket qua
    for (int i = 0; i < n; ++i) {
        arr[i] = -arr[i] - 1;
    }
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i] << (i + 1 < v.size() ? ", " : "");
    }
    std::cout << "]";
}

int main() {
    // Test 1: Hoan vi co ban 5 phan tu
    {
        std::vector<int> original = {1, 3, 4, 2, 0};
        std::vector<int> arr = original;
        std::vector<int> expected = {4, 0, 3, 1, 2};
        rearrangeArray(arr);

        std::cout << "Test 1\nInput: ";
        printVector(original);
        std::cout << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
        for (size_t i = 0; i < original.size(); ++i) {
            assert(arr[original[i]] == static_cast<int>(i));
        }
    }

    // Test 2: Hoan vi 4 phan tu gom ca diem co dinh va chu trinh
    {
        std::vector<int> original = {1, 3, 0, 2};
        std::vector<int> arr = original;
        std::vector<int> expected = {2, 0, 3, 1};
        rearrangeArray(arr);

        std::cout << "Test 2\nInput: ";
        printVector(original);
        std::cout << "\nOutput: ";
        printVector(arr);
        std::cout << "\nExpected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 3: Truong hop bien (1 phan tu, mang rong, va hoan vi dong nhat)
    {
        std::vector<int> arrSingle = {0};
        std::vector<int> expectedSingle = {0};
        rearrangeArray(arrSingle);

        std::cout << "Test 3\nInput: [0]\nOutput: ";
        printVector(arrSingle);
        std::cout << "\nExpected: ";
        printVector(expectedSingle);
        std::cout << "\n\n";

        assert(arrSingle == expectedSingle);

        std::vector<int> arrEmpty;
        rearrangeArray(arrEmpty);
        assert(arrEmpty.empty());

        std::vector<int> arrIdentity = {0, 1, 2, 3};
        std::vector<int> expectedIdentity = {0, 1, 2, 3};
        rearrangeArray(arrIdentity);
        assert(arrIdentity == expectedIdentity);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

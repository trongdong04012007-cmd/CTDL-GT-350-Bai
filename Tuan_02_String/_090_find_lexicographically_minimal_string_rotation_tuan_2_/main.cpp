#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Thuat toan Booth tim phep xoay vong nho nhat theo thu tu tu dien trong O(n)
std::string minimalStringRotation(const std::string& s) {
    int n = static_cast<int>(s.size());
    if (n <= 1) {
        return s;
    }

    // Nhan doi chuoi de mo phong tat ca cac phep xoay vong bang cua so do dai n
    std::string ss = s + s;
    // Mang that bai (failure function) tuong tu KMP
    std::vector<int> f(2 * n, -1);
    int k = 0; // Chi so bat dau cua phep xoay nho nhat tim duoc den hien tai

    for (int j = 1; j < 2 * n; ++j) {
        char sj = ss[j];
        int i = f[j - k - 1];

        while (i != -1 && sj != ss[k + i + 1]) {
            if (sj < ss[k + i + 1]) {
                k = j - i - 1;
            }
            i = f[i];
        }

        if (sj != ss[k + i + 1]) {
            // Khi i == -1 thi k + i + 1 == k
            if (sj < ss[k]) {
                k = j;
            }
            f[j - k] = -1;
        } else {
            f[j - k] = i + 1;
        }
    }

    return ss.substr(k, static_cast<size_t>(n));
}

void runTest(int testId, const std::string& input, const std::string& expected) {
    std::string output = minimalStringRotation(input);

    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : \"" << input << "\"\n";
    std::cout << "  Output  : \"" << output << "\"\n";
    std::cout << "  Expected: \"" << expected << "\"\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: Chuoi thong thuong
    runTest(1, "bbaaccaadd", "aaccaaddbb");

    // Test 2: Chuoi rong va chuoi 1 ky tu
    runTest(2, "", "");
    runTest(3, "z", "z");

    // Test 4: Chuoi co nhieu ky tu giong nhau / xoay o giua
    runTest(4, "acab", "abac");

    // Test 5: Tat ca ky tu giong nhau
    runTest(5, "aaaa", "aaaa");

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

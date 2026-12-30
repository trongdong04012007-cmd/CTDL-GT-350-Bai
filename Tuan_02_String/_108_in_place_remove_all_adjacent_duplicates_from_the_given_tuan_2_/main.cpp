#include <cassert>
#include <iostream>
#include <string>

// Loai bo cac ky tu trung lap lien ke nhau tai cho (in-place),
// moi nhom ky tu giong nhau lien tiep chi giu lai 1 ky tu dai dien.
void removeAdjacentDuplicates(std::string& s) {
    int n = (int)s.length();
    if (n <= 1) {
        return;
    }

    int writeIdx = 0;
    char prev = '\0';

    // Duyet qua chuoi va chi ghi ky tu moi neu no khac ky tu truoc do
    for (int i = 0; i < n; ++i) {
        if (writeIdx == 0 || s[i] != prev) {
            s[writeIdx] = s[i];
            prev = s[i];
            ++writeIdx;
        }
    }

    // Cat bo phan du thua o cuoi chuoi
    s.resize((size_t)writeIdx);
}

void runTest(int testId, const std::string& input, const std::string& expected) {
    std::string work = input;
    removeAdjacentDuplicates(work);
    std::cout << "Test " << testId
              << " | Input: \"" << input << "\""
              << " | Output: \"" << work << "\""
              << " | Expected: \"" << expected << "\""
              << std::endl;
    assert(work == expected);
}

int main() {
    runTest(1, "AABBBCDDD", "ABCD");
    runTest(2, "AAAA", "A");
    runTest(3, "ABCDE", "ABCDE");
    runTest(4, "", "");
    runTest(5, "aabbccaa", "abca");

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

#include <cassert>
#include <iostream>
#include <string>

// Ham loai bo cac ky tu trung lap lien ke (giu lai 1 ky tu cho moi nhom lien tiep)
std::string removeAdjacentDuplicates(std::string s) {
    int n = (int)s.size();
    if (n <= 1) {
        return s;
    }

    // Ky thuat hai con tro tai cho: 'writeIdx' giu vi tri ghi tiep theo
    int writeIdx = 1;
    for (int readIdx = 1; readIdx < n; ++readIdx) {
        // Chi ghi neu ky tu hien tai khac ky tu cuoi cung da ghi
        if (s[readIdx] != s[writeIdx - 1]) {
            s[writeIdx++] = s[readIdx];
        }
    }

    s.resize(writeIdx);
    return s;
}

int main() {
    // Test 1: Chuoi co nhieu nhom ky tu trung lap lien ke
    {
        std::string input = "AABBBCDDD";
        std::string expected = "ABCD";
        std::string output = removeAdjacentDuplicates(input);

        std::cout << "Test 1:\nInput: \"" << input << "\"\nOutput: \"" << output
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(output == expected);
    }

    // Test 2: Chuoi rong va chuoi 1 ky tu / toan bo giong nhau
    {
        std::string inputEmpty = "";
        std::string expectedEmpty = "";
        std::string outputEmpty = removeAdjacentDuplicates(inputEmpty);

        std::cout << "Test 2a (empty):\nInput: \"" << inputEmpty << "\"\nOutput: \""
                  << outputEmpty << "\"\nExpected: \"" << expectedEmpty << "\"\n\n";
        assert(outputEmpty == expectedEmpty);

        std::string inputSame = "ZZZZZZ";
        std::string expectedSame = "Z";
        std::string outputSame = removeAdjacentDuplicates(inputSame);

        std::cout << "Test 2b (all same):\nInput: \"" << inputSame << "\"\nOutput: \""
                  << outputSame << "\"\nExpected: \"" << expectedSame << "\"\n\n";
        assert(outputSame == expectedSame);
    }

    // Test 3: Chuoi co cac ky tu trung nhau nhung khong lien ke, va chuoi khong trung lap
    {
        std::string inputNonAdj = "ABBCCBA";
        std::string expectedNonAdj = "ABCBA";
        std::string outputNonAdj = removeAdjacentDuplicates(inputNonAdj);

        std::cout << "Test 3a (non-adjacent duplicates kept):\nInput: \"" << inputNonAdj
                  << "\"\nOutput: \"" << outputNonAdj << "\"\nExpected: \""
                  << expectedNonAdj << "\"\n\n";
        assert(outputNonAdj == expectedNonAdj);

        std::string inputUnique = "ABCDEF";
        std::string expectedUnique = "ABCDEF";
        std::string outputUnique = removeAdjacentDuplicates(inputUnique);

        std::cout << "Test 3b (no duplicates):\nInput: \"" << inputUnique
                  << "\"\nOutput: \"" << outputUnique << "\"\nExpected: \""
                  << expectedUnique << "\"\n\n";
        assert(outputUnique == expectedUnique);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

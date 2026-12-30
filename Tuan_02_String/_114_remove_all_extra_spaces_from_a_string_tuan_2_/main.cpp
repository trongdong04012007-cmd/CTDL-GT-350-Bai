#include <cassert>
#include <iostream>
#include <string>

// Ham xoa tat ca khoang trang thua (dau, cuoi, va giua cac tu) tai cho (in-place)
std::string removeExtraSpaces(std::string s) {
    int n = (int)s.size();
    int writeIdx = 0;
    int readIdx = 0;

    // Bo qua toan bo khoang trang o dau chuoi
    while (readIdx < n && s[readIdx] == ' ') {
        ++readIdx;
    }

    bool needSpace = false;
    while (readIdx < n) {
        if (s[readIdx] != ' ') {
            // Chi chen 1 dau cach truoc tu moi neu truoc do da co tu
            if (needSpace) {
                s[writeIdx++] = ' ';
                needSpace = false;
            }
            s[writeIdx++] = s[readIdx];
        } else {
            // Danh dau da gap khoang trang sau mot tu
            needSpace = true;
        }
        ++readIdx;
    }

    // Cat bo phan du thua o cuoi chuoi
    s.resize(writeIdx);
    return s;
}

int main() {
    // Test 1: Chuoi co nhieu khoang trang o dau, giua va cuoi
    {
        std::string input = "   Hello    World   from   C++   ";
        std::string expected = "Hello World from C++";
        std::string output = removeExtraSpaces(input);

        std::cout << "Test 1:\nInput: \"" << input << "\"\nOutput: \"" << output
                  << "\"\nExpected: \"" << expected << "\"\n\n";
        assert(output == expected);
    }

    // Test 2: Chuoi chi chua khoang trang hoac chuoi rong
    {
        std::string inputSpaces = "      ";
        std::string expectedSpaces = "";
        std::string outputSpaces = removeExtraSpaces(inputSpaces);

        std::cout << "Test 2a (only spaces):\nInput: \"" << inputSpaces << "\"\nOutput: \""
                  << outputSpaces << "\"\nExpected: \"" << expectedSpaces << "\"\n\n";
        assert(outputSpaces == expectedSpaces);

        std::string inputEmpty = "";
        std::string expectedEmpty = "";
        std::string outputEmpty = removeExtraSpaces(inputEmpty);

        std::cout << "Test 2b (empty string):\nInput: \"" << inputEmpty << "\"\nOutput: \""
                  << outputEmpty << "\"\nExpected: \"" << expectedEmpty << "\"\n\n";
        assert(outputEmpty == expectedEmpty);
    }

    // Test 3: Chuoi khong co khoang trang thua hoac chi co 1 tu
    {
        std::string inputSingle = "  Algorithm  ";
        std::string expectedSingle = "Algorithm";
        std::string outputSingle = removeExtraSpaces(inputSingle);

        std::cout << "Test 3a (single word):\nInput: \"" << inputSingle << "\"\nOutput: \""
                  << outputSingle << "\"\nExpected: \"" << expectedSingle << "\"\n\n";
        assert(outputSingle == expectedSingle);

        std::string inputClean = "Clean string";
        std::string expectedClean = "Clean string";
        std::string outputClean = removeExtraSpaces(inputClean);

        std::cout << "Test 3b (already clean):\nInput: \"" << inputClean << "\"\nOutput: \""
                  << outputClean << "\"\nExpected: \"" << expectedClean << "\"\n\n";
        assert(outputClean == expectedClean);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

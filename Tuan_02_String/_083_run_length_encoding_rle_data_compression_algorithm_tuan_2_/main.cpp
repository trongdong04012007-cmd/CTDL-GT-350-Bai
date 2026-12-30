#include <cassert>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>

// Chuyen so nguyen duong sang chuoi (an toan tren moi phien ban GCC/MinGW C++11)
std::string intToString(int value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

// Nen chuoi bang thuat toan Run Length Encoding (RLE): <so_lan><ky_tu>
std::string encodeRLE(const std::string& input) {
    if (input.empty()) {
        return "";
    }

    std::string encoded;
    int n = static_cast<int>(input.size());
    int i = 0;

    // Duyet qua tung nhom ky tu giong nhau lien tiep
    while (i < n) {
        char currentChar = input[i];
        int count = 0;

        while (i < n && input[i] == currentChar) {
            ++count;
            ++i;
        }

        encoded += intToString(count);
        encoded += currentChar;
    }

    return encoded;
}

// Giai nen chuoi RLE (ho tro chuoi goc khong chua ky tu chu so)
std::string decodeRLE(const std::string& encoded) {
    std::string decoded;
    int n = static_cast<int>(encoded.size());
    int i = 0;

    while (i < n) {
        int count = 0;
        // Doc phan so lan lap
        while (i < n && std::isdigit(static_cast<unsigned char>(encoded[i]))) {
            count = count * 10 + (encoded[i] - '0');
            ++i;
        }
        // Doc ky tu can lap lai
        if (i < n && count > 0) {
            decoded.append(static_cast<std::size_t>(count), encoded[i]);
            ++i;
        }
    }

    return decoded;
}

int main() {
    // Test 1: Chuoi co ban voi nhieu nhom ky tu lap lai
    {
        std::string input = "WWWWWWWWWWWWBWWWWWWWWWWWWBBBWWWWWWWWWWWWWWWWWWWWWWWWB";
        std::string expected = "12W1B12W3B24W1B";
        std::string output = encodeRLE(input);
        std::string decoded = decodeRLE(output);

        std::cout << "Test 1\n";
        std::cout << "Input: " << input << "\n";
        std::cout << "Output: " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(output == expected);
        assert(decoded == input);
    }

    // Test 2: Chuoi rong va chuoi 1 ky tu (truong hop bien)
    {
        std::string inputEmpty = "";
        std::string expectedEmpty = "";
        std::string outputEmpty = encodeRLE(inputEmpty);

        std::string inputSingle = "X";
        std::string expectedSingle = "1X";
        std::string outputSingle = encodeRLE(inputSingle);

        std::cout << "Test 2\n";
        std::cout << "Input: \"\" and \"X\"\n";
        std::cout << "Output: \"" << outputEmpty << "\" and \"" << outputSingle << "\"\n";
        std::cout << "Expected: \"" << expectedEmpty << "\" and \"" << expectedSingle << "\"\n\n";

        assert(outputEmpty == expectedEmpty);
        assert(outputSingle == expectedSingle);
        assert(decodeRLE(outputEmpty) == inputEmpty);
        assert(decodeRLE(outputSingle) == inputSingle);
    }

    // Test 3: Chuoi khong co ky tu nao lap lien tiep
    {
        std::string input = "ABCDA";
        std::string expected = "1A1B1C1D1A";
        std::string output = encodeRLE(input);
        std::string decoded = decodeRLE(output);

        std::cout << "Test 3\n";
        std::cout << "Input: " << input << "\n";
        std::cout << "Output: " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(output == expected);
        assert(decoded == input);
    }

    // Test 4: Chuoi gom cac nhom lap voi so luong tang dan
    {
        std::string input = "ABBCCCDDDD";
        std::string expected = "1A2B3C4D";
        std::string output = encodeRLE(input);
        std::string decoded = decodeRLE(output);

        std::cout << "Test 4\n";
        std::cout << "Input: " << input << "\n";
        std::cout << "Output: " << output << "\n";
        std::cout << "Expected: " << expected << "\n\n";

        assert(output == expected);
        assert(decoded == input);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

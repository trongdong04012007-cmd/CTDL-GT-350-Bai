#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui tim tat ca cac cach phan hoach chuoi thanh cac chuoi con khong giao nhau
void partitionSubstrings(const std::string& s, size_t start,
                         std::vector<std::string>& current,
                         std::vector<std::vector<std::string> >& result) {
    // Khi da duyet het chuoi, luu lai mot to hop hop le
    if (start == s.size()) {
        result.push_back(current);
        return;
    }

    // Thu tat ca chuoi con bat dau tai vi tri start co do dai tu 1 den het chuoi
    for (size_t end = start; end < s.size(); ++end) {
        current.push_back(s.substr(start, end - start + 1));
        partitionSubstrings(s, end + 1, current, result);
        current.pop_back();
    }
}

std::vector<std::vector<std::string> > findAllCombinations(const std::string& s) {
    std::vector<std::vector<std::string> > result;
    if (s.empty()) {
        return result;
    }
    std::vector<std::string> current;
    partitionSubstrings(s, 0, current, result);
    return result;
}

void printCombinations(const std::vector<std::vector<std::string> >& combs) {
    if (combs.empty()) {
        std::cout << "(empty)";
        return;
    }
    for (size_t i = 0; i < combs.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "[";
        for (size_t j = 0; j < combs[i].size(); ++j) {
            if (j > 0) {
                std::cout << " ";
            }
            std::cout << combs[i][j];
        }
        std::cout << "]";
    }
}

int main() {
    // Test 1: Chuoi do dai 4 ("ABCD") -> 2^(4-1) = 8 to hop
    {
        std::string s = "ABCD";
        std::vector<std::vector<std::string> > out = findAllCombinations(s);

        std::vector<std::vector<std::string> > expected;
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("B"); v.push_back("C"); v.push_back("D");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("B"); v.push_back("CD");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("BC"); v.push_back("D");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("BCD");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("AB"); v.push_back("C"); v.push_back("D");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("AB"); v.push_back("CD");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("ABC"); v.push_back("D");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("ABCD");
            expected.push_back(v);
        }

        std::cout << "Test 1\nInput: \"" << s << "\"\nOutput: ";
        printCombinations(out);
        std::cout << "\nExpected: ";
        printCombinations(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Chuoi 1 ky tu ("X")
    {
        std::string s = "X";
        std::vector<std::vector<std::string> > out = findAllCombinations(s);
        std::vector<std::vector<std::string> > expected(1);
        expected[0].push_back("X");

        std::cout << "Test 2\nInput: \"" << s << "\"\nOutput: ";
        printCombinations(out);
        std::cout << "\nExpected: ";
        printCombinations(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Chuoi rong ("")
    {
        std::string s = "";
        std::vector<std::vector<std::string> > out = findAllCombinations(s);
        std::vector<std::vector<std::string> > expected;

        std::cout << "Test 3\nInput: \"" << s << "\"\nOutput: ";
        printCombinations(out);
        std::cout << "\nExpected: ";
        printCombinations(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 4: Chuoi co ky tu trung lap ("AAB") -> van sinh du 4 cach phan hoach vi tri
    {
        std::string s = "AAB";
        std::vector<std::vector<std::string> > out = findAllCombinations(s);
        std::vector<std::vector<std::string> > expected;
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("A"); v.push_back("B");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("A"); v.push_back("AB");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("AA"); v.push_back("B");
            expected.push_back(v);
        }
        {
            std::vector<std::string> v;
            v.push_back("AAB");
            expected.push_back(v);
        }

        std::cout << "Test 4\nInput: \"" << s << "\"\nOutput: ";
        printCombinations(out);
        std::cout << "\nExpected: ";
        printCombinations(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

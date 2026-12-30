#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui phan hoach chuoi thanh cac chuoi con khong chong cheo
void findCombinations(const std::string& s,
                      int start,
                      std::vector<std::string>& current,
                      std::vector<std::vector<std::string> >& result) {
    // Neu da xet het chuoi thi luu lai mot cach phan hoach hop le
    if (start == (int)s.size()) {
        result.push_back(current);
        return;
    }

    // Thu tat ca cac do dai chuoi con co the bat dau tu vi tri 'start'
    for (int len = 1; start + len <= (int)s.size(); ++len) {
        current.push_back(s.substr(start, len));
        findCombinations(s, start + len, current, result);
        current.pop_back(); // Quay lui
    }
}

std::vector<std::vector<std::string> > breakStringIntoSubstrings(const std::string& s) {
    std::vector<std::vector<std::string> > result;
    if (s.empty()) {
        return result;
    }
    std::vector<std::string> current;
    findCombinations(s, 0, current, result);
    return result;
}

void printPartitions(const std::vector<std::vector<std::string> >& partitions) {
    std::cout << "[";
    for (int i = 0; i < (int)partitions.size(); ++i) {
        std::cout << "[";
        for (int j = 0; j < (int)partitions[i].size(); ++j) {
            std::cout << "\"" << partitions[i][j] << "\"";
            if (j + 1 < (int)partitions[i].size()) std::cout << ", ";
        }
        std::cout << "]";
        if (i + 1 < (int)partitions.size()) std::cout << ", ";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Chuoi co ban do dai 3 ("ABC") -> 2^(3-1) = 4 cach tach
    {
        std::string input = "ABC";
        std::vector<std::vector<std::string> > expected;
        expected.push_back(std::vector<std::string>{"A", "B", "C"});
        expected.push_back(std::vector<std::string>{"A", "BC"});
        expected.push_back(std::vector<std::string>{"AB", "C"});
        expected.push_back(std::vector<std::string>{"ABC"});

        std::vector<std::vector<std::string> > output = breakStringIntoSubstrings(input);
        std::cout << "Test 1:\nInput: \"" << input << "\"\nOutput: ";
        printPartitions(output);
        std::cout << "\nExpected: ";
        printPartitions(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Chuoi co 1 ky tu ("Z") -> 1 cach tach
    {
        std::string input = "Z";
        std::vector<std::vector<std::string> > expected;
        expected.push_back(std::vector<std::string>{"Z"});

        std::vector<std::vector<std::string> > output = breakStringIntoSubstrings(input);
        std::cout << "Test 2:\nInput: \"" << input << "\"\nOutput: ";
        printPartitions(output);
        std::cout << "\nExpected: ";
        printPartitions(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Chuoi rong va chuoi co ky tu trung lap ("AA")
    {
        std::string inputEmpty = "";
        std::vector<std::vector<std::string> > expectedEmpty;
        std::vector<std::vector<std::string> > outputEmpty = breakStringIntoSubstrings(inputEmpty);

        std::cout << "Test 3a (empty):\nInput: \"" << inputEmpty << "\"\nOutput: ";
        printPartitions(outputEmpty);
        std::cout << "\nExpected: ";
        printPartitions(expectedEmpty);
        std::cout << "\n\n";
        assert(outputEmpty == expectedEmpty);

        std::string inputDup = "AA";
        std::vector<std::vector<std::string> > expectedDup;
        expectedDup.push_back(std::vector<std::string>{"A", "A"});
        expectedDup.push_back(std::vector<std::string>{"AA"});

        std::vector<std::vector<std::string> > outputDup = breakStringIntoSubstrings(inputDup);
        std::cout << "Test 3b (duplicate chars):\nInput: \"" << inputDup << "\"\nOutput: ";
        printPartitions(outputDup);
        std::cout << "\nExpected: ";
        printPartitions(expectedDup);
        std::cout << "\n\n";
        assert(outputDup == expectedDup);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

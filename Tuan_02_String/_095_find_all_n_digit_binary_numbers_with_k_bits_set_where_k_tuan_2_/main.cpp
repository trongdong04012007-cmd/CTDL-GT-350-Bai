#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui sinh cac chuoi nhi phan do dai n co dung k bit 1
void generateKSetBits(int n, int k, int pos, int ones, std::string& current,
                      std::vector<std::string>& out) {
    // Cat tia: neu so bit 1 hien tai vuot qua k hoac khong du vi tri de dat du k bit 1
    int remaining = n - pos;
    if (ones > k || ones + remaining < k) {
        return;
    }

    // Truong hop co so: da duyet het n vi tri va dat dung k bit 1
    if (pos == n) {
        out.push_back(current);
        return;
    }

    // Thu dat '0' truoc de dam bao thu tu tu dien
    current[pos] = '0';
    generateKSetBits(n, k, pos + 1, ones, current, out);

    // Thu dat '1' neu van con can them bit 1
    if (ones < k) {
        current[pos] = '1';
        generateKSetBits(n, k, pos + 1, ones + 1, current, out);
    }
}

// Tra ve tat ca so nhi phan N chu so voi k bit 1 (k chay tu 1 den N)
std::vector<std::vector<std::string> > findAllBinaryKSetBits(int n) {
    std::vector<std::vector<std::string> > result;
    if (n <= 0) {
        return result;
    }

    std::string current(n, '0');
    for (int k = 1; k <= n; ++k) {
        std::vector<std::string> group;
        generateKSetBits(n, k, 0, 0, current, group);
        result.push_back(group);
    }
    return result;
}

void printGroups(const std::vector<std::vector<std::string> >& groups) {
    if (groups.empty()) {
        std::cout << "(empty)";
        return;
    }
    for (size_t i = 0; i < groups.size(); ++i) {
        if (i > 0) {
            std::cout << " | ";
        }
        std::cout << "k=" << (i + 1) << ": [";
        for (size_t j = 0; j < groups[i].size(); ++j) {
            if (j > 0) {
                std::cout << ", ";
            }
            std::cout << groups[i][j];
        }
        std::cout << "]";
    }
}

int main() {
    // Test 1: Truong hop co ban N = 3
    {
        int n = 3;
        std::vector<std::vector<std::string> > out = findAllBinaryKSetBits(n);
        std::vector<std::vector<std::string> > expected(3);
        expected[0].push_back("001");
        expected[0].push_back("010");
        expected[0].push_back("100");
        expected[1].push_back("011");
        expected[1].push_back("101");
        expected[1].push_back("110");
        expected[2].push_back("111");

        std::cout << "Test 1\nInput: N = " << n << "\nOutput: ";
        printGroups(out);
        std::cout << "\nExpected: ";
        printGroups(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 2: Truong hop nho N = 1
    {
        int n = 1;
        std::vector<std::vector<std::string> > out = findAllBinaryKSetBits(n);
        std::vector<std::vector<std::string> > expected(1);
        expected[0].push_back("1");

        std::cout << "Test 2\nInput: N = " << n << "\nOutput: ";
        printGroups(out);
        std::cout << "\nExpected: ";
        printGroups(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 3: Truong hop bien N = 0 (khong co chuoi nao)
    {
        int n = 0;
        std::vector<std::vector<std::string> > out = findAllBinaryKSetBits(n);
        std::vector<std::vector<std::string> > expected;

        std::cout << "Test 3\nInput: N = " << n << "\nOutput: ";
        printGroups(out);
        std::cout << "\nExpected: ";
        printGroups(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    // Test 4: Truong hop N = 2
    {
        int n = 2;
        std::vector<std::vector<std::string> > out = findAllBinaryKSetBits(n);
        std::vector<std::vector<std::string> > expected(2);
        expected[0].push_back("01");
        expected[0].push_back("10");
        expected[1].push_back("11");

        std::cout << "Test 4\nInput: N = " << n << "\nOutput: ";
        printGroups(out);
        std::cout << "\nExpected: ";
        printGroups(expected);
        std::cout << "\n\n";
        assert(out == expected);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

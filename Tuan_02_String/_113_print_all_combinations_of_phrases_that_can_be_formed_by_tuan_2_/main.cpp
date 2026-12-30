#include <cassert>
#include <iostream>
#include <string>
#include <vector>

// Ham de quy quay lui (DFS) chon 1 tu tu moi danh sach de tao cum tu
void generateCombinations(const std::vector<std::vector<std::string> >& lists,
                          int index,
                          std::string currentPhrase,
                          std::vector<std::string>& result) {
    // Neu da duyet het tat ca cac danh sach, luu ket qua
    if (index == (int)lists.size()) {
        result.push_back(currentPhrase);
        return;
    }

    // Duyet qua tung tu trong danh sach thu 'index'
    for (int i = 0; i < (int)lists[index].size(); ++i) {
        std::string nextPhrase = currentPhrase;
        if (!nextPhrase.empty()) {
            nextPhrase += " ";
        }
        nextPhrase += lists[index][i];
        generateCombinations(lists, index + 1, nextPhrase, result);
    }
}

// Ham tra ve tat ca cac to hop cum tu co the tao thanh
std::vector<std::string> getAllPhraseCombinations(const std::vector<std::vector<std::string> >& lists) {
    std::vector<std::string> result;
    if (lists.empty()) {
        return result;
    }

    // Neu bat ky danh sach nao rong thi khong the tao duoc cum tu nao
    for (int i = 0; i < (int)lists.size(); ++i) {
        if (lists[i].empty()) {
            return result;
        }
    }

    generateCombinations(lists, 0, "", result);
    return result;
}

void printLists(const std::vector<std::vector<std::string> >& lists) {
    std::cout << "[";
    for (int i = 0; i < (int)lists.size(); ++i) {
        std::cout << "[";
        for (int j = 0; j < (int)lists[i].size(); ++j) {
            std::cout << "\"" << lists[i][j] << "\"";
            if (j + 1 < (int)lists[i].size()) std::cout << ", ";
        }
        std::cout << "]";
        if (i + 1 < (int)lists.size()) std::cout << ", ";
    }
    std::cout << "]";
}

void printPhrases(const std::vector<std::string>& phrases) {
    std::cout << "[";
    for (int i = 0; i < (int)phrases.size(); ++i) {
        std::cout << "\"" << phrases[i] << "\"";
        if (i + 1 < (int)phrases.size()) std::cout << ", ";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban voi 3 danh sach tu
    {
        std::vector<std::vector<std::string> > input;
        input.push_back(std::vector<std::string>{"John", "Emma"});
        input.push_back(std::vector<std::string>{"Plays", "Hates"});
        input.push_back(std::vector<std::string>{"Cricket", "Soccer"});

        std::vector<std::string> expected{
            "John Plays Cricket",
            "John Plays Soccer",
            "John Hates Cricket",
            "John Hates Soccer",
            "Emma Plays Cricket",
            "Emma Plays Soccer",
            "Emma Hates Cricket",
            "Emma Hates Soccer"
        };

        std::vector<std::string> output = getAllPhraseCombinations(input);
        std::cout << "Test 1:\nInput: ";
        printLists(input);
        std::cout << "\nOutput: ";
        printPhrases(output);
        std::cout << "\nExpected: ";
        printPhrases(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 2: Truong hop co danh sach chi chua 1 tu
    {
        std::vector<std::vector<std::string> > input;
        input.push_back(std::vector<std::string>{"Hello"});
        input.push_back(std::vector<std::string>{"World", "C++", "Algo"});

        std::vector<std::string> expected{
            "Hello World",
            "Hello C++",
            "Hello Algo"
        };

        std::vector<std::string> output = getAllPhraseCombinations(input);
        std::cout << "Test 2:\nInput: ";
        printLists(input);
        std::cout << "\nOutput: ";
        printPhrases(output);
        std::cout << "\nExpected: ";
        printPhrases(expected);
        std::cout << "\n\n";
        assert(output == expected);
    }

    // Test 3: Truong hop bien - danh sach rong hoac co mot danh sach con rong
    {
        std::vector<std::vector<std::string> > inputEmpty;
        std::vector<std::string> expectedEmpty;
        std::vector<std::string> outputEmpty = getAllPhraseCombinations(inputEmpty);

        std::cout << "Test 3a (empty outer list):\nInput: ";
        printLists(inputEmpty);
        std::cout << "\nOutput: ";
        printPhrases(outputEmpty);
        std::cout << "\nExpected: ";
        printPhrases(expectedEmpty);
        std::cout << "\n\n";
        assert(outputEmpty == expectedEmpty);

        std::vector<std::vector<std::string> > inputWithEmptySub;
        inputWithEmptySub.push_back(std::vector<std::string>{"A", "B"});
        inputWithEmptySub.push_back(std::vector<std::string>());
        inputWithEmptySub.push_back(std::vector<std::string>{"C"});

        std::vector<std::string> outputSub = getAllPhraseCombinations(inputWithEmptySub);
        std::cout << "Test 3b (empty inner list):\nInput: ";
        printLists(inputWithEmptySub);
        std::cout << "\nOutput: ";
        printPhrases(outputSub);
        std::cout << "\nExpected: ";
        printPhrases(expectedEmpty);
        std::cout << "\n\n";
        assert(outputSub == expectedEmpty);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

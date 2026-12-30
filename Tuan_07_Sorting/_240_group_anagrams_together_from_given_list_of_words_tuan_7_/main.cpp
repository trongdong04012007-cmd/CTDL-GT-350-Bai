#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// Gom nhom cac tu la dao ngu (anagram) cua nhau theo thu tu xuat hien
std::vector<std::vector<std::string> > groupAnagrams(const std::vector<std::string>& words) {
    std::vector<std::vector<std::string> > groups;
    std::unordered_map<std::string, size_t> keyToIndex;

    for (size_t i = 0; i < words.size(); ++i) {
        // Sap xep ky tu cua tu de tao khoa chuan hoa (canonical key)
        std::string key = words[i];
        std::sort(key.begin(), key.end());

        std::unordered_map<std::string, size_t>::const_iterator it = keyToIndex.find(key);
        if (it == keyToIndex.end()) {
            keyToIndex[key] = groups.size();
            groups.push_back(std::vector<std::string>(1, words[i]));
        } else {
            groups[it->second].push_back(words[i]);
        }
    }

    return groups;
}

std::string formatWords(const std::vector<std::string>& words) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << "\"" << words[i] << "\"";
    }
    oss << "]";
    return oss.str();
}

std::string formatGroups(const std::vector<std::vector<std::string> >& groups) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < groups.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << formatWords(groups[i]);
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Danh sach tu co ban voi nhieu nhom anagram
    std::vector<std::string> in1;
    in1.push_back("eat");
    in1.push_back("tea");
    in1.push_back("tan");
    in1.push_back("ate");
    in1.push_back("nat");
    in1.push_back("bat");
    std::vector<std::vector<std::string> > out1 = groupAnagrams(in1);
    std::vector<std::vector<std::string> > exp1;
    exp1.push_back(std::vector<std::string>());
    exp1[0].push_back("eat");
    exp1[0].push_back("tea");
    exp1[0].push_back("ate");
    exp1.push_back(std::vector<std::string>());
    exp1[1].push_back("tan");
    exp1[1].push_back("nat");
    exp1.push_back(std::vector<std::string>());
    exp1[2].push_back("bat");
    std::cout << "Test 1 | Input: " << formatWords(in1)
              << " | Output: " << formatGroups(out1)
              << " | Expected: " << formatGroups(exp1) << std::endl;
    assert(out1 == exp1);

    // Test 2: Danh sach rong
    std::vector<std::string> in2;
    std::vector<std::vector<std::string> > out2 = groupAnagrams(in2);
    std::vector<std::vector<std::string> > exp2;
    std::cout << "Test 2 | Input: " << formatWords(in2)
              << " | Output: " << formatGroups(out2)
              << " | Expected: " << formatGroups(exp2) << std::endl;
    assert(out2 == exp2);

    // Test 3: Tu trung lap, 1 ky tu va khong co anagram
    std::vector<std::string> in3;
    in3.push_back("a");
    in3.push_back("b");
    in3.push_back("a");
    in3.push_back("abc");
    in3.push_back("cba");
    in3.push_back("xyz");
    std::vector<std::vector<std::string> > out3 = groupAnagrams(in3);
    std::vector<std::vector<std::string> > exp3;
    exp3.push_back(std::vector<std::string>());
    exp3[0].push_back("a");
    exp3[0].push_back("a");
    exp3.push_back(std::vector<std::string>());
    exp3[1].push_back("b");
    exp3.push_back(std::vector<std::string>());
    exp3[2].push_back("abc");
    exp3[2].push_back("cba");
    exp3.push_back(std::vector<std::string>());
    exp3[3].push_back("xyz");
    std::cout << "Test 3 | Input: " << formatWords(in3)
              << " | Output: " << formatGroups(out3)
              << " | Expected: " << formatGroups(exp3) << std::endl;
    assert(out3 == exp3);

    // Test 4: Co chuoi rong trong danh sach
    std::vector<std::string> in4;
    in4.push_back("");
    in4.push_back("ab");
    in4.push_back("");
    in4.push_back("ba");
    std::vector<std::vector<std::string> > out4 = groupAnagrams(in4);
    std::vector<std::vector<std::string> > exp4;
    exp4.push_back(std::vector<std::string>());
    exp4[0].push_back("");
    exp4[0].push_back("");
    exp4.push_back(std::vector<std::string>());
    exp4[1].push_back("ab");
    exp4[1].push_back("ba");
    std::cout << "Test 4 | Input: " << formatWords(in4)
              << " | Output: " << formatGroups(out4)
              << " | Expected: " << formatGroups(exp4) << std::endl;
    assert(out4 == exp4);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

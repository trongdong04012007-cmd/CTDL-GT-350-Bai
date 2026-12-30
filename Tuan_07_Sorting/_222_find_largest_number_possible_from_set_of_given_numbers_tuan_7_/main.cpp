#include <algorithm>
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Ham so sanh tuy chinh: dat a truoc b neu chuoi ghep (a + b) lon hon (b + a)
static bool compareLargest(const std::string& a, const std::string& b) {
    return (a + b) > (b + a);
}

// Tim so lon nhat co the ghep tu tap cac so nguyen khong am
std::string findLargestNumber(const std::vector<int>& nums) {
    if (nums.empty()) {
        return "";
    }

    std::vector<std::string> strs;
    strs.reserve(nums.size());
    for (size_t i = 0; i < nums.size(); ++i) {
        std::ostringstream oss;
        oss << nums[i];
        strs.push_back(oss.str());
    }

    std::sort(strs.begin(), strs.end(), compareLargest);

    // Neu phan tu lon nhat sau khi sap xep la "0" thi tat ca deu la 0
    if (strs[0] == "0") {
        return "0";
    }

    std::string result;
    for (size_t i = 0; i < strs.size(); ++i) {
        result += strs[i];
    }
    return result;
}

static std::string vecToString(const std::vector<int>& v) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << v[i];
    }
    oss << "]";
    return oss.str();
}

static void runTest(int testId,
                    const std::vector<int>& nums,
                    const std::string& expected) {
    std::cout << "Test " << testId << "\n";
    std::cout << "  Input   : " << vecToString(nums) << "\n";

    std::string output = findLargestNumber(nums);

    std::cout << "  Output  : " << output << "\n";
    std::cout << "  Expected: " << expected << "\n\n";

    assert(output == expected);
}

int main() {
    // Test 1: Truong hop co ban
    runTest(1, {10, 68, 75, 7, 21, 12}, "77568211210");

    // Test 2: Cac so co cung tien to (3 vs 30 vs 34)
    runTest(2, {3, 30, 34, 5, 9}, "9534330");

    // Test 3: Truong hop toan so 0
    runTest(3, {0, 0, 0}, "0");

    // Test 4: Truong hop 1 phan tu va mang rong
    runTest(4, {42}, "42");
    runTest(5, {}, "");

    std::cout << "All tests passed!\n";
    return 0;
}

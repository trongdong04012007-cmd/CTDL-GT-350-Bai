#include <cassert>
#include <cstddef>
#include <iostream>
#include <vector>

struct FloorCeilResult {
    bool hasFloor;
    int floorVal;
    bool hasCeil;
    int ceilVal;
};

// Tim Floor (lon nhat <= x) va Ceil (nho nhat >= x) trong mang da sap xep
FloorCeilResult findFloorAndCeil(const std::vector<int>& nums, int x) {
    FloorCeilResult res = {false, 0, false, 0};
    if (nums.empty()) {
        return res;
    }

    int left = 0;
    int right = static_cast<int>(nums.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == x) {
            res.hasFloor = true;
            res.floorVal = nums[mid];
            res.hasCeil = true;
            res.ceilVal = nums[mid];
            return res;
        } else if (nums[mid] < x) {
            // nums[mid] la mot ung vien hop le cho Floor
            res.hasFloor = true;
            res.floorVal = nums[mid];
            left = mid + 1;
        } else {
            // nums[mid] la mot ung vien hop le cho Ceil
            res.hasCeil = true;
            res.ceilVal = nums[mid];
            right = mid - 1;
        }
    }

    return res;
}

void printArray(const std::vector<int>& nums) {
    std::cout << "[";
    for (std::size_t i = 0; i < nums.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << nums[i];
    }
    std::cout << "]";
}

void printResult(const FloorCeilResult& res) {
    std::cout << "(Floor: ";
    if (res.hasFloor) {
        std::cout << res.floorVal;
    } else {
        std::cout << "None";
    }
    std::cout << ", Ceil: ";
    if (res.hasCeil) {
        std::cout << res.ceilVal;
    } else {
        std::cout << "None";
    }
    std::cout << ")";
}

void runTest(int testId, const std::vector<int>& nums, int x, const FloorCeilResult& expected) {
    FloorCeilResult actual = findFloorAndCeil(nums, x);
    std::cout << "Test " << testId << "\n";
    std::cout << "Input: nums = ";
    printArray(nums);
    std::cout << ", x = " << x << "\n";
    std::cout << "Output: ";
    printResult(actual);
    std::cout << "\n";
    std::cout << "Expected: ";
    printResult(expected);
    std::cout << "\n\n";

    assert(actual.hasFloor == expected.hasFloor);
    if (expected.hasFloor) {
        assert(actual.floorVal == expected.floorVal);
    }
    assert(actual.hasCeil == expected.hasCeil);
    if (expected.hasCeil) {
        assert(actual.ceilVal == expected.ceilVal);
    }
}

int main() {
    runTest(1, {1, 4, 6, 8, 9}, 5, {true, 4, true, 6});
    runTest(2, {1, 4, 6, 8, 9}, 6, {true, 6, true, 6});
    runTest(3, {-10, -3, 0, 4, 4, 9}, -15, {false, 0, true, -10});
    runTest(4, {-10, -3, 0, 4, 4, 9}, 12, {true, 9, false, 0});
    runTest(5, {}, 5, {false, 0, false, 0});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

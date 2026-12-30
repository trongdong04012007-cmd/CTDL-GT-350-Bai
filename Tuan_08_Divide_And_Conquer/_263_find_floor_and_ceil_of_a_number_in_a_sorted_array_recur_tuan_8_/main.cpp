#include <iostream>
#include <vector>
#include <cassert>

// Cau truc luu ket qua Floor va Ceil cua x trong mang
struct FloorCeilResult {
    bool hasFloor;
    int floorVal;
    bool hasCeil;
    int ceilVal;
};

// Ham de quy tim dong thoi Floor (phan tu lon nhat <= x) va Ceil (phan tu nho nhat >= x)
void findFloorAndCeilRec(const std::vector<int>& arr, int low, int high, int x, FloorCeilResult& res) {
    if (low > high) {
        return;
    }

    int mid = low + (high - low) / 2;

    if (arr[mid] == x) {
        // Neu tim thay x thi ca Floor va Ceil deu la x
        res.hasFloor = true;
        res.floorVal = arr[mid];
        res.hasCeil = true;
        res.ceilVal = arr[mid];
        return;
    } else if (arr[mid] < x) {
        // arr[mid] la ung vien cho Floor, tim tiep ben phai de co gia tri gan x hon
        res.hasFloor = true;
        res.floorVal = arr[mid];
        findFloorAndCeilRec(arr, mid + 1, high, x, res);
    } else {
        // arr[mid] la ung vien cho Ceil, tim tiep ben trai de co gia tri gan x hon
        res.hasCeil = true;
        res.ceilVal = arr[mid];
        findFloorAndCeilRec(arr, low, mid - 1, x, res);
    }
}

FloorCeilResult findFloorAndCeil(const std::vector<int>& arr, int x) {
    FloorCeilResult res = {false, 0, false, 0};
    if (!arr.empty()) {
        findFloorAndCeilRec(arr, 0, static_cast<int>(arr.size()) - 1, x, res);
    }
    return res;
}

void printArray(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

void printResult(const FloorCeilResult& res) {
    std::cout << "Floor = ";
    if (res.hasFloor) std::cout << res.floorVal;
    else std::cout << "None";
    std::cout << ", Ceil = ";
    if (res.hasCeil) std::cout << res.ceilVal;
    else std::cout << "None";
}

int main() {
    // Test 1: Mang co ban voi x nam giua, nho hon min, lon hon max va bang phan tu
    {
        std::vector<int> arr = {1, 4, 6, 8, 9};
        FloorCeilResult r1 = findFloorAndCeil(arr, 5);
        std::cout << "Test 1a - Input: arr = ";
        printArray(arr);
        std::cout << ", x = 5 | Output: ";
        printResult(r1);
        std::cout << " | Expected: Floor = 4, Ceil = 6\n";
        assert(r1.hasFloor && r1.floorVal == 4);
        assert(r1.hasCeil && r1.ceilVal == 6);

        FloorCeilResult r2 = findFloorAndCeil(arr, 0);
        std::cout << "Test 1b - Input: arr = ";
        printArray(arr);
        std::cout << ", x = 0 | Output: ";
        printResult(r2);
        std::cout << " | Expected: Floor = None, Ceil = 1\n";
        assert(!r2.hasFloor);
        assert(r2.hasCeil && r2.ceilVal == 1);

        FloorCeilResult r3 = findFloorAndCeil(arr, 10);
        std::cout << "Test 1c - Input: arr = ";
        printArray(arr);
        std::cout << ", x = 10 | Output: ";
        printResult(r3);
        std::cout << " | Expected: Floor = 9, Ceil = None\n";
        assert(r3.hasFloor && r3.floorVal == 9);
        assert(!r3.hasCeil);
    }

    // Test 2: Truong hop bien (mang rong va mang 1 phan tu)
    {
        std::vector<int> emptyArr;
        FloorCeilResult rEmpty = findFloorAndCeil(emptyArr, 5);
        std::cout << "Test 2a - Input: arr = [], x = 5 | Output: ";
        printResult(rEmpty);
        std::cout << " | Expected: Floor = None, Ceil = None\n";
        assert(!rEmpty.hasFloor && !rEmpty.hasCeil);

        std::vector<int> singleArr = {7};
        FloorCeilResult rSingle = findFloorAndCeil(singleArr, 7);
        std::cout << "Test 2b - Input: arr = [7], x = 7 | Output: ";
        printResult(rSingle);
        std::cout << " | Expected: Floor = 7, Ceil = 7\n";
        assert(rSingle.hasFloor && rSingle.floorVal == 7);
        assert(rSingle.hasCeil && rSingle.ceilVal == 7);
    }

    // Test 3: Mang co so am va phan tu trung lap
    {
        std::vector<int> arr = {-10, -3, -3, 0, 5, 5, 12};
        FloorCeilResult rNeg = findFloorAndCeil(arr, -4);
        std::cout << "Test 3a - Input: arr = ";
        printArray(arr);
        std::cout << ", x = -4 | Output: ";
        printResult(rNeg);
        std::cout << " | Expected: Floor = -10, Ceil = -3\n";
        assert(rNeg.hasFloor && rNeg.floorVal == -10);
        assert(rNeg.hasCeil && rNeg.ceilVal == -3);

        FloorCeilResult rDup = findFloorAndCeil(arr, 5);
        std::cout << "Test 3b - Input: arr = ";
        printArray(arr);
        std::cout << ", x = 5 | Output: ";
        printResult(rDup);
        std::cout << " | Expected: Floor = 5, Ceil = 5\n";
        assert(rDup.hasFloor && rDup.floorVal == 5);
        assert(rDup.hasCeil && rDup.ceilVal == 5);
    }

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

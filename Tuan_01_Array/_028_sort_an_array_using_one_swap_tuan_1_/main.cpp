#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

// Sap xep mang chi bang toi da 1 phep hoan doi hai phan tu (O(n) thoi gian, O(1) bo nho)
// Tra ve true neu mang da duoc sap xep tang dan (khong giam), false neu can nhieu hon 1 swap
bool sortUsingOneSwap(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return true;
    }

    // Tim vi tri dau tien tu trai sang ma arr[x] > arr[x + 1]
    int x = -1;
    for (int i = 0; i + 1 < n; ++i) {
        if (arr[i] > arr[i + 1]) {
            x = i;
            break;
        }
    }

    // Mang da duoc sap xep san
    if (x == -1) {
        return true;
    }

    // Neu co cac phan tu trung gia tri voi arr[x] o ben trai, lui ve phan tu dau tien
    while (x > 0 && arr[x - 1] == arr[x]) {
        --x;
    }

    // Tim vi tri dau tien tu phai sang ma arr[y] < arr[y - 1]
    int y = -1;
    for (int j = n - 1; j > 0; --j) {
        if (arr[j] < arr[j - 1]) {
            y = j;
            break;
        }
    }

    // Neu co cac phan tu trung gia tri voi arr[y] o ben phai, tien toi phan tu cuoi cung
    while (y + 1 < n && arr[y + 1] == arr[y]) {
        ++y;
    }

    std::swap(arr[x], arr[y]);

    // Kiem tra lai xem mang da thuc su duoc sap xep hay chua
    if (!std::is_sorted(arr.begin(), arr.end())) {
        std::swap(arr[x], arr[y]); // Hoan tac neu khong the sap xep chi voi 1 swap
        return false;
    }
    return true;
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

void runTest(int testId,
             std::vector<int> arr,
             bool expectedOk,
             const std::vector<int>& expectedArr) {
    std::cout << "Test " << testId << " | Input: ";
    printArray(arr);
    bool ok = sortUsingOneSwap(arr);
    std::cout << " | Output: (ok=" << (ok ? "true" : "false") << ") ";
    printArray(arr);
    std::cout << " | Expected: (ok=" << (expectedOk ? "true" : "false") << ") ";
    printArray(expectedArr);
    std::cout << "\n";

    assert(ok == expectedOk);
    assert(arr == expectedArr);
}

int main() {
    // Test 1: Hai phan tu khong lien ke bi doi cho cho nhau
    runTest(1, {3, 8, 6, 7, 5, 9}, true, {3, 5, 6, 7, 8, 9});

    // Test 2: Hai phan tu lien ke bi doi cho cho nhau
    runTest(2, {3, 5, 7, 6, 8, 9}, true, {3, 5, 6, 7, 8, 9});

    // Test 3: Mang co phan tu trung lap bi doi cho
    runTest(3, {1, 5, 3, 3, 7}, true, {1, 3, 3, 5, 7});
    runTest(4, {2, 2, 1, 2}, true, {1, 2, 2, 2});

    // Test 5: Truong hop bien (mang rong, 1 phan tu, da sap xep)
    runTest(5, {}, true, {});
    runTest(6, {10}, true, {10});
    runTest(7, {1, 2, 3, 4}, true, {1, 2, 3, 4});

    // Test 8: Mang khong the sap xep chi bang mot lan swap
    runTest(8, {5, 4, 3, 2, 1}, false, {5, 4, 3, 2, 1});

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

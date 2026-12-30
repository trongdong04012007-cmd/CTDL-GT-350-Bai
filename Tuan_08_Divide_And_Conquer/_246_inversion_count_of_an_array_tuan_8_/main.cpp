#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Tron hai mang con [low .. mid] va [mid + 1 .. high], dong thoi dem nghich the cheo
long long mergeAndCount(std::vector<int>& arr, std::vector<int>& temp, int low, int mid, int high) {
    int i = low;
    int j = mid + 1;
    int k = low;
    long long inversions = 0;

    while (i <= mid && j <= high) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            // arr[i] > arr[j] => moi phan tu tu i den mid deu lon hon arr[j]
            temp[k++] = arr[j++];
            inversions += (long long)(mid - i + 1);
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= high) {
        temp[k++] = arr[j++];
    }

    for (int idx = low; idx <= high; ++idx) {
        arr[idx] = temp[idx];
    }

    return inversions;
}

long long mergeSortAndCount(std::vector<int>& arr, std::vector<int>& temp, int low, int high) {
    if (low >= high) {
        return 0;
    }

    int mid = low + (high - low) / 2;
    long long count = 0;
    count += mergeSortAndCount(arr, temp, low, mid);
    count += mergeSortAndCount(arr, temp, mid + 1, high);
    count += mergeAndCount(arr, temp, low, mid, high);
    return count;
}

// Dem so cap nghich the (i < j va arr[i] > arr[j]) ma khong lam thay doi mang goc
long long countInversions(std::vector<int> arr) {
    if (arr.size() <= 1) {
        return 0;
    }
    std::vector<int> temp(arr.size());
    return mergeSortAndCount(arr, temp, 0, (int)arr.size() - 1);
}

std::string formatArray(const std::vector<int>& arr) {
    std::ostringstream oss;
    oss << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        if (i > 0) {
            oss << ", ";
        }
        oss << arr[i];
    }
    oss << "]";
    return oss.str();
}

int main() {
    // Test 1: Mang co ban voi 5 nghich the: (9,6), (9,4), (9,5), (6,4), (6,5)
    int raw1[] = {1, 9, 6, 4, 5};
    std::vector<int> arr1(raw1, raw1 + sizeof(raw1) / sizeof(raw1[0]));
    long long out1 = countInversions(arr1);
    long long exp1 = 5;
    std::cout << "Test 1 | Input: " << formatArray(arr1)
              << " | Output: " << out1 << " | Expected: " << exp1 << std::endl;
    assert(out1 == exp1);

    // Test 2: Mang giam dan hoan toan: N * (N - 1) / 2 nghich the
    int raw2[] = {5, 4, 3, 2, 1};
    std::vector<int> arr2(raw2, raw2 + sizeof(raw2) / sizeof(raw2[0]));
    long long out2 = countInversions(arr2);
    long long exp2 = 10;
    std::cout << "Test 2 | Input: " << formatArray(arr2)
              << " | Output: " << out2 << " | Expected: " << exp2 << std::endl;
    assert(out2 == exp2);

    // Test 3: Truong hop bien - mang tang dan, toan phan tu bang nhau, 1 phan tu, rong
    int raw3a[] = {1, 2, 3, 4, 5};
    std::vector<int> arr3a(raw3a, raw3a + sizeof(raw3a) / sizeof(raw3a[0]));
    long long out3a = countInversions(arr3a);
    std::cout << "Test 3a | Input: " << formatArray(arr3a)
              << " | Output: " << out3a << " | Expected: 0" << std::endl;
    assert(out3a == 0);

    std::vector<int> arr3b(3, 2);
    long long out3b = countInversions(arr3b);
    std::cout << "Test 3b | Input: " << formatArray(arr3b)
              << " | Output: " << out3b << " | Expected: 0" << std::endl;
    assert(out3b == 0);

    std::vector<int> arr3c(1, 10);
    long long out3c = countInversions(arr3c);
    std::cout << "Test 3c | Input: [10] | Output: " << out3c
              << " | Expected: 0" << std::endl;
    assert(out3c == 0);

    std::vector<int> arr3d;
    long long out3d = countInversions(arr3d);
    std::cout << "Test 3d | Input: [] | Output: " << out3d
              << " | Expected: 0" << std::endl;
    assert(out3d == 0);

    // Test 4: So am va trung lap: (2,-1), (2,-1), (2,0), (3,-1), (3,0) -> 5
    int raw4[] = {2, -1, 3, -1, 0};
    std::vector<int> arr4(raw4, raw4 + sizeof(raw4) / sizeof(raw4[0]));
    long long out4 = countInversions(arr4);
    long long exp4 = 5;
    std::cout << "Test 4 | Input: " << formatArray(arr4)
              << " | Output: " << out4 << " | Expected: " << exp4 << std::endl;
    assert(out4 == exp4);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}

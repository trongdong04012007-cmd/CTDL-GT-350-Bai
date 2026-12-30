#include <cassert>
#include <iostream>
#include <vector>

// Tron hai mang con da sap xep: arr[left..mid] va arr[mid+1..right]
void mergeSubarrays(std::vector<int>& arr, std::vector<int>& aux,
                    int left, int mid, int right) {
    // Sao chep doan [left..right] sang mang phu aux
    for (int i = left; i <= right; ++i) {
        aux[i] = arr[i];
    }

    int i = left;
    int j = mid + 1;
    int k = left;

    // Chon phan tu nho hon tu hai nua de ghi lai vao arr
    while (i <= mid && j <= right) {
        if (aux[i] <= aux[j]) {
            arr[k++] = aux[i++];
        } else {
            arr[k++] = aux[j++];
        }
    }

    // Sao chep phan con lai cua nua ben trai (neu co)
    while (i <= mid) {
        arr[k++] = aux[i++];
    }

    // Phan con lai cua nua ben phai (neu co) da nam dung vi tri trong arr
}

void mergeSortRecursive(std::vector<int>& arr, std::vector<int>& aux,
                        int left, int right) {
    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;
    mergeSortRecursive(arr, aux, left, mid);
    mergeSortRecursive(arr, aux, mid + 1, right);

    // Toi uu nho: neu phan tu lon nhat ben trai <= nho nhat ben phai thi khong can tron
    if (arr[mid] <= arr[mid + 1]) {
        return;
    }

    mergeSubarrays(arr, aux, left, mid, right);
}

void mergeSort(std::vector<int>& arr) {
    int n = static_cast<int>(arr.size());
    if (n <= 1) {
        return;
    }
    std::vector<int> aux(n);
    mergeSortRecursive(arr, aux, 0, n - 1);
}

void printVector(const std::vector<int>& arr) {
    std::cout << "[";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i];
        if (i + 1 < arr.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang co ban voi so duong va am
    {
        std::vector<int> input = {12, 3, 18, 24, 0, 5, -2};
        std::vector<int> expected = {-2, 0, 3, 5, 12, 18, 24};
        std::vector<int> arr = input;

        mergeSort(arr);

        std::cout << "Test 1:\n";
        std::cout << "  Input:    ";
        printVector(input);
        std::cout << "\n  Output:   ";
        printVector(arr);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 2: Mang co nhieu gia tri trung lap va sap xep giam dan
    {
        std::vector<int> input = {10, 7, 7, 5, 2, 2, 0, -5};
        std::vector<int> expected = {-5, 0, 2, 2, 5, 7, 7, 10};
        std::vector<int> arr = input;

        mergeSort(arr);

        std::cout << "Test 2:\n";
        std::cout << "  Input:    ";
        printVector(input);
        std::cout << "\n  Output:   ";
        printVector(arr);
        std::cout << "\n  Expected: ";
        printVector(expected);
        std::cout << "\n\n";

        assert(arr == expected);
    }

    // Test 3: Truong hop bien (mang rong, 1 phan tu, da sap xep)
    {
        std::vector<int> emptyArr;
        std::vector<int> singleArr = {-7};
        std::vector<int> sortedArr = {1, 2, 3, 4, 5, 6};

        mergeSort(emptyArr);
        mergeSort(singleArr);
        mergeSort(sortedArr);

        std::vector<int> expSingle = {-7};
        std::vector<int> expSorted = {1, 2, 3, 4, 5, 6};

        std::cout << "Test 3:\n";
        std::cout << "  Input:    [], [-7], [1, 2, 3, 4, 5, 6]\n";
        std::cout << "  Output:   ";
        printVector(emptyArr);
        std::cout << ", ";
        printVector(singleArr);
        std::cout << ", ";
        printVector(sortedArr);
        std::cout << "\n  Expected: [], [-7], [1, 2, 3, 4, 5, 6]\n\n";

        assert(emptyArr.empty());
        assert(singleArr == expSingle);
        assert(sortedArr == expSorted);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

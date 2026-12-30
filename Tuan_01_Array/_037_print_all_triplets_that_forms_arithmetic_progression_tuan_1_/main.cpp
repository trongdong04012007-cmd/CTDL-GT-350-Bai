#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct Triplet {
    int first;
    int second;
    int third;

    bool operator==(const Triplet& other) const {
        return first == other.first && second == other.second && third == other.third;
    }
};

// Tim tat ca cac bo ba duy nhat (a, b, c) tao thanh cap so cong (a <= b <= c, 2*b == a + c)
std::vector<Triplet> findAPTriplets(std::vector<int> arr) {
    std::vector<Triplet> result;
    int n = static_cast<int>(arr.size());
    if (n < 3) {
        return result;
    }

    // Sap xep mang de ap dung ky thuat co dinh phan tu giua + hai con tro
    std::sort(arr.begin(), arr.end());

    for (int j = 1; j < n - 1; ++j) {
        // Xu ly truong hop cong sai d = 0: bo ba (v, v, v) chi ghi nhan 1 lan
        if (arr[j - 1] == arr[j] && arr[j] == arr[j + 1]) {
            if (j == 1 || arr[j - 2] != arr[j]) {
                Triplet t = {arr[j], arr[j], arr[j]};
                result.push_back(t);
            }
        }

        // Neu arr[j] == arr[j - 1], moi bo ba voi cong sai d > 0 co trung tam la arr[j]
        // da duoc tim het tai lan xuat hien dau tien cua gia tri arr[j]
        if (arr[j] == arr[j - 1]) {
            continue;
        }

        int i = j - 1;
        int k = j + 1;
        // Bo qua cac phan tu bang arr[j] o ben phai de dam bao arr[i] < arr[j] < arr[k]
        while (k < n && arr[k] == arr[j]) {
            ++k;
        }

        long long target = 2LL * static_cast<long long>(arr[j]);
        while (i >= 0 && k < n) {
            long long sum = static_cast<long long>(arr[i]) + static_cast<long long>(arr[k]);
            if (sum == target) {
                Triplet t = {arr[i], arr[j], arr[k]};
                result.push_back(t);

                int valI = arr[i];
                int valK = arr[k];
                while (i >= 0 && arr[i] == valI) {
                    --i;
                }
                while (k < n && arr[k] == valK) {
                    ++k;
                }
            } else if (sum < target) {
                ++k;
            } else {
                --i;
            }
        }
    }

    return result;
}

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

void printTriplets(const std::vector<Triplet>& triplets) {
    std::cout << "[";
    for (size_t i = 0; i < triplets.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << "(" << triplets[i].first << ", "
                  << triplets[i].second << ", "
                  << triplets[i].third << ")";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Mang tang dan gom cac so nguyen phan biet
    {
        std::vector<int> arr = {1, 3, 5, 6, 8, 9, 15};
        std::vector<Triplet> expected = {
            {1, 3, 5},
            {1, 5, 9},
            {3, 6, 9},
            {1, 8, 15},
            {3, 9, 15}
        };
        std::vector<Triplet> output = findAPTriplets(arr);

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Mang it hon 3 phan tu (truong hop bien)
    {
        std::vector<int> arr = {5, 10};
        std::vector<Triplet> expected;
        std::vector<Triplet> output = findAPTriplets(arr);

        std::cout << "Test 2:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Mang chua sap xep, co so am va phan tu trung lap
    {
        std::vector<int> arr = {4, -2, 1, 1, 1, 7, 1};
        std::vector<Triplet> expected = {
            {-2, 1, 4},
            {1, 1, 1},
            {1, 4, 7}
        };
        std::vector<Triplet> output = findAPTriplets(arr);

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

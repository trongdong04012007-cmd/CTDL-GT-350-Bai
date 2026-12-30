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

// Tim tat ca cac bo ba duy nhat (a, b, c) voi 0 < a <= b <= c tao thanh cap so nhan (b^2 == a * c)
std::vector<Triplet> findGPTriplets(std::vector<int> arr) {
    std::vector<Triplet> result;
    int n = static_cast<int>(arr.size());
    if (n < 3) {
        return result;
    }

    // Sap xep mang theo thu tu tang dan
    std::sort(arr.begin(), arr.end());

    for (int j = 1; j < n - 1; ++j) {
        if (arr[j] <= 0) {
            continue;
        }

        // Truong hop cong boi r = 1: bo ba (v, v, v) voi v > 0
        if (arr[j - 1] == arr[j] && arr[j] == arr[j + 1]) {
            if (j == 1 || arr[j - 2] != arr[j]) {
                Triplet t = {arr[j], arr[j], arr[j]};
                result.push_back(t);
            }
        }

        // Bo qua neu arr[j] trung voi phan tu truoc (da xet cho r > 1)
        if (arr[j] == arr[j - 1]) {
            continue;
        }

        int i = j - 1;
        int k = j + 1;
        while (k < n && arr[k] == arr[j]) {
            ++k;
        }

        long long target = static_cast<long long>(arr[j]) * static_cast<long long>(arr[j]);
        while (i >= 0 && arr[i] > 0 && k < n) {
            long long prod = static_cast<long long>(arr[i]) * static_cast<long long>(arr[k]);
            if (prod == target) {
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
            } else if (prod < target) {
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
    // Test 1: Mang co ban voi cong boi nguyen
    {
        std::vector<int> arr = {1, 2, 6, 10, 18, 54};
        std::vector<Triplet> expected = {
            {2, 6, 18},
            {6, 18, 54}
        };
        std::vector<Triplet> output = findGPTriplets(arr);

        std::cout << "Test 1:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 2: Mang lon hon co nhieu bo ba cap so nhan
    {
        std::vector<int> arr = {2, 8, 10, 15, 16, 30, 32, 64};
        std::vector<Triplet> expected = {
            {2, 8, 32},
            {8, 16, 32},
            {16, 32, 64}
        };
        std::vector<Triplet> output = findGPTriplets(arr);

        std::cout << "Test 2:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);
    }

    // Test 3: Cong boi huu ty (3/2), trung lap (r = 1), va mang it hon 3 phan tu
    {
        std::vector<int> arr = {9, 4, 6, 4, 4, 12};
        std::vector<Triplet> expected = {
            {4, 4, 4},
            {4, 6, 9}
        };
        std::vector<Triplet> output = findGPTriplets(arr);

        std::cout << "Test 3:\n";
        std::cout << "  Input: arr = "; printVector(arr); std::cout << "\n";
        std::cout << "  Output: "; printTriplets(output); std::cout << "\n";
        std::cout << "  Expected: "; printTriplets(expected); std::cout << "\n";
        assert(output == expected);

        std::vector<int> shortArr = {1, 4};
        assert(findGPTriplets(shortArr).empty());
    }

    std::cout << "All tests passed!\n";
    return 0;
}

#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

struct Interval {
    int start;
    int end;

    Interval(int s, int e) : start(s), end(e) {}

    bool operator==(const Interval& other) const {
        return start == other.start && end == other.end;
    }
};

// Comparator sap xep cac khoang theo diem bat dau tang dan, neu bang thi theo diem ket thuc tang dan
bool compareInterval(const Interval& a, const Interval& b) {
    if (a.start != b.start) {
        return a.start < b.start;
    }
    return a.end < b.end;
}

// Hop nhat tat ca cac khoang chong lan nhau
std::vector<Interval> mergeOverlappingIntervals(std::vector<Interval> intervals) {
    std::vector<Interval> merged;
    if (intervals.empty()) {
        return merged;
    }

    // Sap xep cac khoang truoc khi duyet hop nhat tuyen tinh
    std::sort(intervals.begin(), intervals.end(), compareInterval);

    merged.push_back(intervals[0]);
    for (size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i].start <= merged.back().end) {
            merged.back().end = std::max(merged.back().end, intervals[i].end);
        } else {
            merged.push_back(intervals[i]);
        }
    }

    return merged;
}

void printIntervals(const std::vector<Interval>& intervals) {
    std::cout << "[";
    for (size_t i = 0; i < intervals.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }
        std::cout << "[" << intervals[i].start << ", " << intervals[i].end << "]";
    }
    std::cout << "]";
}

int main() {
    // Test 1: Truong hop co ban gom nhieu khoang chong lan va tiep giap
    {
        std::vector<Interval> intervals = {
            Interval(1, 5), Interval(2, 3), Interval(4, 6),
            Interval(7, 8), Interval(8, 10), Interval(12, 15)
        };
        std::vector<Interval> out = mergeOverlappingIntervals(intervals);
        std::vector<Interval> expected = {
            Interval(1, 6), Interval(7, 10), Interval(12, 15)
        };

        std::cout << "Test 1 | Input: ";
        printIntervals(intervals);
        std::cout << " | Output: ";
        printIntervals(out);
        std::cout << " | Expected: ";
        printIntervals(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 2: Cac khoang long nhau va chua toa do am, chua duoc sap xep
    {
        std::vector<Interval> intervals = {
            Interval(2, 5), Interval(-5, 0), Interval(1, 10),
            Interval(-10, -2), Interval(-3, -1)
        };
        std::vector<Interval> out = mergeOverlappingIntervals(intervals);
        std::vector<Interval> expected = {
            Interval(-10, 0), Interval(1, 10)
        };

        std::cout << "Test 2 | Input: ";
        printIntervals(intervals);
        std::cout << " | Output: ";
        printIntervals(out);
        std::cout << " | Expected: ";
        printIntervals(expected);
        std::cout << "\n";

        assert(out == expected);
    }

    // Test 3: Truong hop bien (mang rong va mang 1 khoang)
    {
        std::vector<Interval> emptyIn;
        std::vector<Interval> emptyOut = mergeOverlappingIntervals(emptyIn);
        std::cout << "Test 3a | Input: [] | Output: ";
        printIntervals(emptyOut);
        std::cout << " | Expected: []\n";
        assert(emptyOut.empty());

        std::vector<Interval> singleIn = {Interval(3, 7)};
        std::vector<Interval> singleOut = mergeOverlappingIntervals(singleIn);
        std::vector<Interval> singleExp = {Interval(3, 7)};
        std::cout << "Test 3b | Input: ";
        printIntervals(singleIn);
        std::cout << " | Output: ";
        printIntervals(singleOut);
        std::cout << " | Expected: ";
        printIntervals(singleExp);
        std::cout << "\n";
        assert(singleOut == singleExp);
    }

    std::cout << "All tests passed!\n";
    return 0;
}

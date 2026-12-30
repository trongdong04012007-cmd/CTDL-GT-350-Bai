# Bài 233: Selection sort | Iterative & Recursive (Sắp xếp chọn — Lặp & Đệ quy)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_233_selection_sort_iterative_recursive_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Hãy cài đặt thuật toán **Selection Sort (Sắp xếp chọn)** theo cả hai dạng: **Iterative (Lặp)** và **Recursive (Đệ quy)** để sắp xếp mảng theo thứ tự tăng dần.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` đã được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` thao tác tại chỗ (in-place).
- **Ý tưởng:**
  - Tại mỗi bước `i`, đoạn `[0 .. i - 1]` đã được sắp xếp đúng vị trí.
  - Thuật toán tìm phần tử có giá trị nhỏ nhất trong đoạn chưa sắp xếp `[i .. n - 1]`, sau đó hoán đổi phần tử đó với `arr[i]`.
  - Lặp lại (hoặc gọi đệ quy với `start = i + 1`) cho đến khi chỉ còn 1 phần tử cuối cùng.

## 3. Các bước thực hiện giải thuật
### Cách 1: Phiên bản Lặp (Iterative)
1. **Bước 1:** Duyệt chỉ số `i` từ `0` đến `n - 2`.
2. **Bước 2:** Đặt `minIdx = i`, duyệt `j` từ `i + 1` đến `n - 1`; nếu `arr[j] < arr[minIdx]`, cập nhật `minIdx = j`.
3. **Bước 3:** Nếu `minIdx != i`, hoán đổi `arr[i]` và `arr[minIdx]`.

### Cách 2: Phiên bản Đệ quy (Recursive)
1. **Bước 1:** Điều kiện dừng: nếu `start >= n - 1`, thoát khỏi hàm.
2. **Bước 2:** Tìm `minIdx` là vị trí phần tử nhỏ nhất trong đoạn `[start .. n - 1]`.
3. **Bước 3:** Hoán đổi `arr[start]` và `arr[minIdx]` (nếu `minIdx != start`).
4. **Bước 4:** Gọi đệ quy `selectionSortRecursive(arr, start + 1, n)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$ trong mọi trường hợp (tốt nhất, trung bình, xấu nhất) vì luôn cần duyệt tìm giá trị nhỏ nhất trong phần còn lại.
- **Độ phức tạp không gian:**
  - Phiên bản Lặp: $O(1)$.
  - Phiên bản Đệ quy: $O(n)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số âm | `[3, 5, 8, 4, 1, 9, -2]` | `[-2, 1, 3, 4, 5, 8, 9]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng 1 phần tử | `[7]` | `[7]` |
| 4 | Mảng đã sắp xếp có phần tử âm và trùng lặp | `[-5, -5, 0, 2, 2, 10]` | `[-5, -5, 0, 2, 2, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

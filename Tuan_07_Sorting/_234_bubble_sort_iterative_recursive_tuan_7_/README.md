# Bài 234: Bubble sort | Iterative & Recursive (Sắp xếp nổi bọt — Lặp & Đệ quy)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_234_bubble_sort_iterative_recursive_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho mảng số nguyên `arr` gồm `n` phần tử. Hãy cài đặt thuật toán **Bubble Sort (Sắp xếp nổi bọt)** theo cả phiên bản **Iterative (Lặp)** và **Recursive (Đệ quy)** để sắp xếp mảng tăng dần.

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` thao tác tại chỗ (in-place).
- **Ý tưởng:**
  - Duyệt qua từng cặp phần tử liền kề `arr[j]` và `arr[j + 1]`. Nếu `arr[j] > arr[j + 1]`, hoán đổi chúng.
  - Sau mỗi lượt duyệt đầy đủ, phần tử lớn nhất trong phần chưa sắp xếp sẽ "nổi" lên đúng vị trí ở cuối đoạn đó.
  - Dùng cờ `swapped` để tối ưu dừng sớm nếu trong một lượt duyệt không có cặp nào bị hoán đổi (mảng đã sắp xếp xong).

## 3. Các bước thực hiện giải thuật
### Cách 1: Phiên bản Lặp (Iterative)
1. **Bước 1:** Duyệt biến `i` từ `0` đến `n - 2`, khởi tạo `swapped = false`.
2. **Bước 2:** Duyệt `j` từ `0` đến `n - 2 - i`. Nếu `arr[j] > arr[j + 1]`, hoán đổi và đặt `swapped = true`.
3. **Bước 3:** Nếu `swapped == false`, thoát vòng lặp sớm.

### Cách 2: Phiên bản Đệ quy (Recursive)
1. **Bước 1:** Điều kiện dừng: nếu `n <= 1`, thoát hàm.
2. **Bước 2:** Duyệt `i` từ `0` đến `n - 2`, hoán đổi các cặp nghịch thế và cập nhật cờ `swapped`.
3. **Bước 3:** Nếu `swapped == false`, thoát sớm. Ngược lại, gọi đệ quy `bubbleSortRecursive(arr, n - 1)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Tốt nhất (mảng đã có thứ tự, có cờ `swapped`): $O(n)$.
  - Trung bình & xấu nhất: $O(n^2)$.
- **Độ phức tạp không gian:**
  - Phiên bản Lặp: $O(1)$.
  - Phiên bản Đệ quy: $O(n)$ cho ngăn xếp lời gọi đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp có số âm | `[3, 5, 8, 4, 1, 9, -2]` | `[-2, 1, 3, 4, 5, 8, 9]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng 1 phần tử | `[100]` | `[100]` |
| 4 | Mảng giảm dần có số âm và trùng lặp | `[9, 4, 4, 0, -1, -3, -3]` | `[-3, -3, -1, 0, 4, 4, 9]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

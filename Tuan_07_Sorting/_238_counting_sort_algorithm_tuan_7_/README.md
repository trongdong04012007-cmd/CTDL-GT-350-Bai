# Bài 238: Counting Sort Algorithm (Thuật toán sắp xếp đếm phân phối)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_238_counting_sort_algorithm_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt thuật toán **Counting Sort (Sắp xếp đếm)** để sắp xếp một mảng số nguyên `arr` theo thứ tự tăng dần. Phiên bản cài đặt cần đảm bảo tính **ổn định (stable)** và hỗ trợ được cả trường hợp mảng có chứa **số âm** (khi miền giá trị `max - min` đủ nhỏ).

**Input:** Mảng số nguyên `arr`.  
**Output:** Mảng `arr` được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:**
  - `std::vector<int> count` có kích thước `k = maxVal - minVal + 1` dùng để đếm tần suất và tính vị trí.
  - `std::vector<int> output` có kích thước `n` để dựng mảng kết quả ổn định.
- **Ý tưởng:**
  - Counting Sort là thuật toán sắp xếp không dựa trên so sánh (non-comparison sorting).
  - Để xử lý cả số âm, ta dịch giá trị `x` về chỉ số `x - minVal` trong mảng `count`.
  - Tính tổng tiền tố (prefix sum) trên `count` để biết vị trí cuối cùng mà mỗi giá trị được đặt vào.
  - Duyệt ngược mảng đầu vào từ phải sang trái để giữ nguyên thứ tự tương đối giữa các phần tử có giá trị bằng nhau.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu kích thước mảng `<= 1`, kết thúc ngay.
2. **Bước 2:** Duyệt mảng để tìm `minVal` và `maxVal`, tính `range = maxVal - minVal + 1`.
3. **Bước 3:** Khởi tạo mảng `count` gồm `range` phần tử bằng `0`; đếm tần suất `count[arr[i] - minVal]++` với mọi `i`.
4. **Bước 4:** Cộng dồn tiền tố: `count[i] += count[i - 1]` với `i` từ `1` đến `range - 1`.
5. **Bước 5:** Duyệt `i` từ `n - 1` về `0`: giảm `count[arr[i] - minVal]` đi `1` và gán `output[count[arr[i] - minVal]] = arr[i]`.
6. **Bước 6:** Hoán đổi `arr` với `output`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + k)$, trong đó $n$ là số phần tử của mảng và $k = \max - \min + 1$ là độ rộng miền giá trị.
- **Độ phức tạp không gian:** $O(n + k)$ cho mảng phụ `output` và mảng đếm `count`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng số nguyên dương có nhiều trùng lặp | `[4, 2, 10, 10, 1, 4, 2, 1, 10]` | `[1, 1, 2, 2, 4, 4, 10, 10, 10]` |
| 2 | Mảng rỗng | `[]` | `[]` |
| 3 | Mảng 1 phần tử | `[5]` | `[5]` |
| 4 | Mảng có cả số âm, số 0 và số dương | `[-5, -10, 0, -3, 8, 5, -1, 10]` | `[-10, -5, -3, -1, 0, 5, 8, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

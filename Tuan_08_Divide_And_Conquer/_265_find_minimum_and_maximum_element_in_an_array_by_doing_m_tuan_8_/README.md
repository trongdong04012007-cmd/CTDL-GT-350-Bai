# Bài 265: Find Minimum and Maximum element in an array by doing minimum comparisons (Tìm phần tử nhỏ nhất và lớn nhất trong mảng với số phép so sánh tối thiểu)

- **Tuần:** Tuần 8 — Divide & Conquer (Array, Divide & Conquer)
- **Thư mục:** `_265_find_minimum_and_maximum_element_in_an_array_by_doing_m_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm `n` phần tử. Hãy tìm giá trị nhỏ nhất (`min`) và giá trị lớn nhất (`max`) của mảng bằng số phép so sánh ít nhất có thể (tối đa $\lceil 3n/2 \rceil - 2$ phép so sánh với $n \ge 2$, thay vì $2n - 2$ phép so sánh như cách duyệt tuyến tính thông thường).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Áp dụng **Chia để trị (Tournament Method / Divide & Conquer)**:
  - Chia mảng thành hai nửa trái và phải tại `mid`.
  - Điểm mấu chốt để giảm số phép so sánh là dừng sớm ở đoạn có **2 phần tử**: chỉ cần **1 phép so sánh** là xác định được cả `min` và `max` cục bộ (thay vì chia tiếp xuống 1 phần tử rồi hợp nhất mất 2 phép so sánh).
  - Khi gộp kết quả từ hai nửa, ta chỉ cần **2 phép so sánh** (`left.min` với `right.min` và `left.max` với `right.max`).
- Tổng số phép so sánh tuân theo hệ thức truy hồi $T(n) = T(\lfloor n/2 \rfloor) + T(\lceil n/2 \rceil) + 2$ với $T(2) = 1, T(1) = 0$, cho kết quả đúng bằng $3n/2 - 2$ khi $n$ là lũy thừa của 2 và không vượt quá $\lceil 3n/2 \rceil - 2$ với mọi $n \ge 2$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra mảng đầu vào: nếu mảng rỗng thì trả về `false` (không có phần tử).
2. **Bước 2:** Gọi hàm đệ quy `findMinMaxRec(arr, 0, n - 1, comparisons)`:
   - Nếu `low == high`: trả về `{arr[low], arr[low]}` (0 phép so sánh).
   - Nếu `low + 1 == high`: so sánh `arr[low]` và `arr[high]` một lần để trả về `{min, max}` (1 phép so sánh).
3. **Bước 3:** Với đoạn dài hơn 2 phần tử, tính `mid = low + (high - low) / 2` và gọi đệ quy cho `[low, mid]` và `[mid + 1, high]`.
4. **Bước 4:** So sánh `leftPair.minVal` với `rightPair.minVal` để lấy `min`, và so sánh `leftPair.maxVal` với `rightPair.maxVal` để lấy `max` (2 phép so sánh).
5. **Bước 5:** Trả về `true` cùng giá trị `minVal`, `maxVal` và tổng số phép so sánh đã thực hiện.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với tối đa $\lceil 3n/2 \rceil - 2$ phép so sánh cho $n \ge 2$ (tối ưu về mặt lý thuyết dựa trên cây quyết định).
- **Độ phức tạp không gian:** $O(\log n)$ cho ngăn xếp lời gọi đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng độ dài lẻ | `[7, 2, 9, 3, 1, 6, 7, 8, 4]` | `min = 1, max = 9` (số phép so sánh $\le 12$) |
| 2 | Trường hợp biên (rỗng và 1 phần tử) | `[]` và `[42]` | `[]`: `valid = false`; `[42]`: `min = 42, max = 42` (`0` so sánh) |
| 3 | Mảng 2 phần tử và mảng chứa số âm, trùng lặp | `[10, -5]` và `[-5, -5, -1, -20, 0, -20, -3, -8]` | `[10, -5]`: `min=-5, max=10` (1 so sánh); mảng âm: `min=-20, max=0` ($\le 10$ so sánh) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

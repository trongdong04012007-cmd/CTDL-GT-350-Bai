# Bài 261: Find Minimum and Maximum element in an array using minimum comparisons (Tìm phần tử nhỏ nhất và lớn nhất với số phép so sánh tối thiểu)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_261_find_minimum_and_maximum_element_in_an_array_using_mini_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums`. Hãy tìm đồng thời giá trị nhỏ nhất (`Min`) và giá trị lớn nhất (`Max`) trong mảng sao cho số lượng phép so sánh giữa các phần tử ít hơn cách duyệt tuần tự thông thường (`2 * (n - 1)` phép so sánh).
- **Input:** Mảng số nguyên `nums` kích thước `n`.
- **Output:** Cặp giá trị `(Min, Max)` cùng với tổng số phép so sánh đã thực hiện (trả về trạng thái không hợp lệ nếu mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` và cấu trúc `MinMaxResult { bool valid; int minVal; int maxVal; }`.
- **Ý tưởng giải thuật (Chia để trị — Tournament Method):**
  - Nếu duyệt tuần tự từng phần tử và cập nhật riêng `min` và `max`, ta mất `2` phép so sánh cho mỗi phần tử (`2(n - 1)` phép so sánh).
  - Với kỹ thuật Chia để trị theo mô hình đấu loại (Tournament):
    - Nếu đoạn chỉ có `1` phần tử: không cần phép so sánh nào (`Min = Max = nums[left]`).
    - Nếu đoạn có `2` phần tử: chỉ cần **1 phép so sánh** duy nhất để xác định cả `Min` lẫn `Max`.
    - Nếu đoạn lớn hơn `2` phần tử: chia đôi mảng thành `[left, mid]` và `[mid + 1, right]`, tìm `(min, max)` của mỗi nửa rồi gộp lại chỉ với **2 phép so sánh** (`min` với `min`, `max` với `max`).
  - Phương pháp này cho công thức truy hồi `T(n) = 2T(n/2) + 2` (với `T(2) = 1`), đạt `3n/2 - 2` phép so sánh khi `n` là lũy thừa của 2 và luôn nhỏ hơn hẳn `2(n - 1)` với mọi `n >= 4`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums` rỗng, trả về `{false, 0, 0}`. Ngược lại gọi hàm đệ quy trên `[0, n - 1]`.
2. **Bước 2 (Cơ sở 1 phần tử):** Nếu `left == right`, trả về `{true, nums[left], nums[left]}` (`0` phép so sánh).
3. **Bước 3 (Cơ sở 2 phần tử):** Nếu `right == left + 1`, so sánh `nums[left] < nums[right]` (`+1` phép so sánh) để trả về cặp `(min, max)`.
4. **Bước 4 (Chia & Trị):** Tính `mid = left + (right - left) / 2`, gọi đệ quy tìm `leftRes` trên `[left, mid]` và `rightRes` trên `[mid + 1, right]`.
5. **Bước 5 (Kết hợp):** So sánh `leftRes.minVal` với `rightRes.minVal` và `leftRes.maxVal` với `rightRes.maxVal` (`+2` phép so sánh) rồi trả về kết quả cuối cùng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — số phép so sánh khoảng `3n/2 - 2` (chính xác `3n/2 - 2` khi `n = 2^k`), giảm khoảng 25% số phép so sánh so với `2n - 2` của cách duyệt thông thường.
- **Độ phức tạp không gian:** `O(log n)` — do chiều sâu ngăn xếp đệ quy của Chia để trị.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng số dương thông thường | `[7, 2, 9, 3, 1, 6, 7, 8, 4]` | `Min = 1, Max = 9` |
| 2 | Mảng toàn số âm | `[-10, -3, -50, -1, -20]` | `Min = -50, Max = -1` |
| 3 | Trường hợp biên: mảng 1 phần tử | `[42]` | `Min = 42, Max = 42` |
| 4 | Mảng có các phần tử trùng nhau | `[5, 5, 5, 5]` | `Min = 5, Max = 5` |
| 5 | Trường hợp biên: mảng rỗng | `[]` | `Empty array` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

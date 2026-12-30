# Bài 055: Count the distinct absolute values in the sorted array (Đếm số giá trị tuyệt đối phân biệt trong mảng đã sắp xếp)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_055_count_the_distinct_absolute_values_in_the_sorted_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` đã được sắp xếp theo thứ tự tăng dần (có thể chứa số âm, số `0`, số dương và các phần tử trùng lặp). Hãy đếm số lượng các giá trị tuyệt đối phân biệt xuất hiện trong mảng.

- **Input:** Mảng số nguyên đã sắp xếp `arr`.
- **Output:** Một số nguyên là số lượng giá trị tuyệt đối phân biệt.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu dùng `std::unordered_set`, ta mất $O(n)$ bộ nhớ phụ. Tận dụng tính chất mảng đã sắp xếp tăng dần, giá trị tuyệt đối lớn nhất luôn nằm ở một trong hai đầu mảng (`arr[left]` hoặc `arr[right]`).
- Ta sử dụng kỹ thuật **Hai con trỏ (Two Pointers)** đi từ hai đầu mảng vào giữa (`left = 0`, `right = n - 1`), chỉ dùng $O(1)$ bộ nhớ phụ.
- Tại mỗi bước, so sánh `|arr[left]|` và `|arr[right]|` (ép kiểu sang `long long` trước khi lấy `std::llabs` để tránh tràn số khi gặp `INT_MIN`), tăng biến đếm cho giá trị tuyệt đối lớn hơn (hoặc cả hai nếu bằng nhau) và bỏ qua mọi phần tử trùng lặp liên tiếp ở đầu tương ứng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng (`n == 0`), trả về `0`. Ngược lại khởi tạo `left = 0`, `right = n - 1`, `count = 0`.
2. **Bước 2:** Lặp khi `left <= right`:
   - Tính `lval = std::llabs((long long)arr[left])` và `rval = std::llabs((long long)arr[right])`.
   - **Trường hợp `lval == rval`:** Tăng `count` thêm `1`, sau đó dịch `left` qua phải để bỏ qua hết các phần tử bằng `arr[left]` ban đầu và dịch `right` qua trái để bỏ qua hết các phần tử bằng `arr[right]` ban đầu.
   - **Trường hợp `lval > rval`:** Tăng `count` thêm `1`, sau đó dịch `left` qua phải bỏ qua các phần tử trùng với `arr[left]` ban đầu.
   - **Trường hợp `lval < rval`:** Tăng `count` thêm `1`, sau đó dịch `right` qua trái bỏ qua các phần tử trùng với `arr[right]` ban đầu.
3. **Bước 3:** Khi `left > right`, kết thúc vòng lặp và trả về `count`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, vì mỗi con trỏ `left` chỉ tăng và `right` chỉ giảm, tổng số lần dịch chuyển không vượt quá $n$ phần tử.
- **Độ phức tạp không gian:** $O(1)$, chỉ sử dụng một vài biến con trỏ và biến đếm cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có số âm, số 0 và trùng lặp | `arr = [-1, -1, 0, 1, 1, 1]` | `2` |
| 2 | Mảng rỗng và mảng 1 phần tử | `[]` và `[-7]` | `0` và `1` |
| 3 | Mảng có `INT_MIN` và cặp đối xứng | `[INT_MIN, -5, -3, -3, 0, 2, 3, 5, 10]` | `6` |
| 4 | Tất cả phần tử giống nhau | `[-4, -4, -4, -4]` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

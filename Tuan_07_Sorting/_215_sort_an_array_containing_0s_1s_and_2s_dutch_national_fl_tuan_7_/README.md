# Bài 215: Sort an array containing 0’s, 1’s and 2’s (Dutch national flag problem) (Bài toán Cờ Hà Lan — sắp xếp mảng gồm 0, 1 và 2)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_215_sort_an_array_containing_0s_1s_and_2s_dutch_national_fl_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` chỉ chứa ba giá trị `0`, `1` và `2`. Hãy sắp xếp mảng theo thứ tự tăng dần (`0` -> `1` -> `2`) tại chỗ trong một lần duyệt với độ phức tạp thời gian $O(n)$ và không gian phụ $O(1)$.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng (Thuật toán Cờ Hà Lan — Dutch National Flag của Edsger Dijkstra):**
  Sử dụng kỹ thuật **phân hoạch 3 đường (3-way partitioning)** với ba con trỏ `low`, `mid`, `high` chia mảng thành 4 vùng:
  - `[0 .. low - 1]`: chứa toàn số `0`.
  - `[low .. mid - 1]`: chứa toàn số `1`.
  - `[mid .. high]`: vùng chưa xét.
  - `[high + 1 .. n - 1]`: chứa toàn số `2`.
- **Cấu trúc dữ liệu:** Thao tác trực tiếp trên `std::vector<int>` với 3 biến chỉ số nguyên `low`, `mid`, `high`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `low = 0`, `mid = 0`, `high = n - 1`.
2. **Bước 2:** Trong khi `mid <= high`, kiểm tra giá trị `nums[mid]`:
   - Nếu `nums[mid] == 0`: hoán đổi `nums[low]` và `nums[mid]`, sau đó tăng cả `low` và `mid` lên `1`.
   - Nếu `nums[mid] == 1`: chỉ tăng `mid` lên `1`.
   - Nếu `nums[mid] == 2`: hoán đổi `nums[mid]` và `nums[high]`, sau đó giảm `high` đi `1` (không tăng `mid` vì phần tử vừa đổi từ cuối về chưa được kiểm tra).
3. **Bước 3:** Khi `mid > high`, mảng đã được sắp xếp hoàn chỉnh.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — mỗi bước lặp tăng `mid` hoặc giảm `high` đi `1`, tổng cộng tối đa $n$ bước lặp.
- **Độ phức tạp không gian:** $O(1)$ — sắp xếp tại chỗ, không dùng bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp đầy đủ `0`, `1`, `2` | `[0, 1, 2, 2, 1, 0, 0, 2, 0, 1, 1, 0]` | `[0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2]` |
| 2 | Mảng đảo ngược hoàn toàn | `[2, 2, 1, 1, 0, 0]` | `[0, 0, 1, 1, 2, 2]` |
| 3 | Biên: rỗng, 1 phần tử, thiếu giá trị `1` | `[]`, `[2]`, `[2, 0, 2, 0, 2]` | `[]`, `[2]`, `[0, 0, 2, 2, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

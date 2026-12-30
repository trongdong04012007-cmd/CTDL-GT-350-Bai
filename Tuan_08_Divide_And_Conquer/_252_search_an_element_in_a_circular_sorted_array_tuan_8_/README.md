# Bài 252: Search an element in a circular sorted array (Tìm kiếm phần tử trong mảng đã sắp xếp xoay vòng)

- **Tuần:** Tuần 8 — Divide & Conquer
- **Thư mục:** `_252_search_an_element_in_a_circular_sorted_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `arr` gồm $n$ phần tử phân biệt được sắp xếp tăng dần rồi xoay vòng một số lần chưa biết, cùng một giá trị mục tiêu `target`. Hãy tìm chỉ số của `target` trong mảng `arr` trong thời gian $O(\log n)$, trả về `-1` nếu không tồn tại.

- **Đầu vào (Input):** Mảng đã sắp xếp xoay vòng `arr` và số nguyên `target`.
- **Đầu ra (Output):** Chỉ số của `target` trong `arr`, hoặc `-1` nếu không tìm thấy.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** `std::vector<int>` lưu trữ mảng xoay vòng.
- **Ý tưởng:** Trong một mảng đã sắp xếp xoay vòng (không trùng lặp), khi ta chia mảng tại vị trí chính giữa `mid`, **ít nhất một trong hai nửa** (`[low, mid]` hoặc `[mid, high]`) chắc chắn đang được sắp xếp tăng dần hoàn toàn.
  - Ta kiểm tra xem nửa nào được sắp xếp dựa vào điều kiện `arr[low] <= arr[mid]`.
  - Khi đã biết nửa nào sắp xếp tăng dần, ta dễ dàng kiểm tra bằng phép so sánh khoảng giá trị xem `target` có nằm trong nửa đó hay không để quyết định giữ nửa đó hay nhảy sang nửa còn lại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `low = 0` và `high = n - 1`.
2. **Bước 2:** Trong khi `low <= high`:
   - Tính `mid = low + (high - low) / 2`. Nếu `arr[mid] == target`, trả về `mid`.
   - Nếu `arr[low] <= arr[mid]` (nửa trái đã sắp xếp):
     - Nếu `arr[low] <= target && target < arr[mid]`, cập nhật `high = mid - 1`.
     - Ngược lại, cập nhật `low = mid + 1`.
   - Ngược lại (nửa phải `[mid, high]` đã sắp xếp):
     - Nếu `arr[mid] < target && target <= arr[high]`, cập nhật `low = mid + 1`.
     - Ngược lại, cập nhật `high = mid - 1`.
3. **Bước 3:** Nếu vòng lặp kết thúc mà chưa thấy `target`, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\log n)$ — Chỉ cần một lần duyệt tìm kiếm nhị phân duy nhất, mỗi bước thu hẹp phạm vi tìm kiếm đi một nửa.
- **Độ phức tạp không gian:** $O(1)$ — Không dùng thêm bộ nhớ phụ tỷ lệ theo $n$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Phần tử ở nửa phải đã sắp xếp | `arr = [9, 10, 2, 5, 6, 8], target = 5` | `3` |
| 2 | Phần tử ở nửa trái đã sắp xếp | `arr = [9, 10, 2, 5, 6, 8], target = 10` | `1` |
| 3 | Mảng có số âm, tìm thấy | `arr = [4, 8, 12, -10, -5, 0, 2], target = -5` | `4` |
| 4 | Không tìm thấy trong mảng xoay vòng | `arr = [4, 8, 12, -10, -5, 0, 2], target = 7` | `-1` |
| 5 | Mảng rỗng | `arr = [], target = 3` | `-1` |
| 6 | Mảng 1 phần tử (tìm thấy) | `arr = [7], target = 7` | `0` |
| 7 | Mảng 1 phần tử (không tìm thấy) | `arr = [7], target = 1` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

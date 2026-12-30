# Bài 257: Search in a nearly sorted array in O(logn) time (Tìm kiếm trong mảng gần như đã sắp xếp với độ phức tạp O(log n))

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_257_search_in_a_nearly_sorted_array_in_o_logn_time_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` **gần như đã sắp xếp** (nearly sorted array), nghĩa là mỗi phần tử vốn ở vị trí `i` trong mảng đã sắp xếp hoàn chỉnh có thể nằm tại một trong ba vị trí `i - 1`, `i`, hoặc `i + 1` trong mảng `nums`. Hãy tìm chỉ số của giá trị `target` trong thời gian `O(log n)`.
- **Input:** Mảng số nguyên `nums` gần như đã sắp xếp và giá trị cần tìm `target`.
- **Output:** Chỉ số của `target` trong `nums` nếu tìm thấy, ngược lại trả về `-1`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>`.
- **Ý tưởng giải thuật (Tìm kiếm nhị phân biến đổi):**
  - Ở tìm kiếm nhị phân thông thường, tại `mid`, ta chỉ so sánh `nums[mid]` với `target`.
  - Vì phần tử ở vị trí `mid` có thể bị dịch sang trái hoặc phải 1 ô, tại mỗi bước ta kiểm tra cả 3 vị trí hợp lệ quanh `mid`: `mid`, `mid - 1` (nếu `mid - 1 >= left`) và `mid + 1` (nếu `mid + 1 <= right`).
  - Nếu cả 3 vị trí đều không bằng `target`:
    - Khi `nums[mid] > target`, mọi phần tử từ vị trí `mid + 2` trở về sau chắc chắn lớn hơn `target` (vì phần tử tại `mid` chỉ lệch tối đa 1 vị trí so với thứ tự chuẩn), nên ta loại bỏ nửa phải và đặt `right = mid - 2`.
    - Khi `nums[mid] < target`, mọi phần tử từ `mid - 2` trở về trước chắc chắn nhỏ hơn `target`, nên ta đặt `left = mid + 2`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums` rỗng, trả về `-1`. Khởi tạo `left = 0`, `right = n - 1`.
2. **Bước 2:** Trong khi `left <= right`:
   - Tính `mid = left + (right - left) / 2`.
   - Kiểm tra lần lượt `nums[mid] == target`, `mid - 1 >= left && nums[mid - 1] == target`, và `mid + 1 <= right && nums[mid + 1] == target`. Nếu khớp vị trí nào thì trả về chỉ số đó ngay.
3. **Bước 3:** Nếu `nums[mid] > target`, cập nhật `right = mid - 2`. Ngược lại, cập nhật `left = mid + 2`.
4. **Bước 4:** Nếu vòng lặp kết thúc mà không tìm thấy, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — mỗi bước thực hiện tối đa 3 phép so sánh hằng số và thu hẹp khoảng tìm kiếm đi một nửa (thậm chí bỏ qua thêm 1 phần tử nữa với `mid ± 2`).
- **Độ phức tạp không gian:** `O(1)` — tìm kiếm lặp tại chỗ không dùng thêm bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tìm phần tử có trong mảng (đúng vị trí `mid`) | `nums = [2, 1, 3, 5, 4, 7, 6, 8, 9], target = 5` | `3` |
| 2 | Tìm phần tử bị dịch sang phải 1 ô | `nums = [2, 1, 3, 5, 4, 7, 6, 8, 9], target = 1` | `1` |
| 3 | Phần tử không tồn tại trong mảng | `nums = [2, 1, 3, 5, 4, 7, 6, 8, 9], target = 10` | `-1` |
| 4 | Trường hợp biên: mảng 1 phần tử âm | `nums = [-5], target = -5` | `0` |
| 5 | Trường hợp biên: mảng rỗng | `nums = [], target = 4` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

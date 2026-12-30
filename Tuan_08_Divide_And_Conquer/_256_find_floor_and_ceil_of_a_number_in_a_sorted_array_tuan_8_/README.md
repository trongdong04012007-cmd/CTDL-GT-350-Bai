# Bài 256: Find Floor and Ceil of a number in a sorted array (Tìm Floor và Ceil của một số trong mảng đã sắp xếp)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_256_find_floor_and_ceil_of_a_number_in_a_sorted_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` đã được sắp xếp tăng dần và một số nguyên `x`. Hãy tìm giá trị **Floor** và **Ceil** của `x` trong mảng:
- **Floor** của `x`: phần tử lớn nhất trong `nums` nhỏ hơn hoặc bằng `x`.
- **Ceil** của `x`: phần tử nhỏ nhất trong `nums` lớn hơn hoặc bằng `x`.
- **Input:** Mảng số nguyên `nums` đã sắp xếp và số nguyên `x`.
- **Output:** Cặp giá trị Floor và Ceil (hoặc trạng thái không tồn tại `None` nếu `x` nhỏ hơn mọi phần tử / lớn hơn mọi phần tử / mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` và cấu trúc `FloorCeilResult` gồm cờ boolean (`hasFloor`, `hasCeil`) cùng giá trị tương ứng (`floorVal`, `ceilVal`) để xử lý chính xác cả trường hợp mảng chứa số âm.
- **Ý tưởng giải thuật (Tìm kiếm nhị phân):**
  - Duyệt tìm kiếm nhị phân trong `[left, right]` và cập nhật dần ứng viên tốt nhất cho Floor và Ceil:
    - Nếu `nums[mid] == x`: `x` vừa là Floor vừa là Ceil, kết thúc ngay.
    - Nếu `nums[mid] < x`: `nums[mid]` là một ứng viên tốt hơn (lớn hơn các ứng viên trước) cho Floor, ta lưu lại và thu hẹp tìm kiếm sang nửa phải `[mid + 1, right]`.
    - Nếu `nums[mid] > x`: `nums[mid]` là một ứng viên tốt hơn (nhỏ hơn các ứng viên trước) cho Ceil, ta lưu lại và thu hẹp tìm kiếm sang nửa trái `[left, mid - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `res = {false, 0, false, 0}`. Nếu `nums` rỗng, trả về `res`.
2. **Bước 2:** Đặt `left = 0`, `right = n - 1`.
3. **Bước 3:** Trong khi `left <= right`:
   - Tính `mid = left + (right - left) / 2`.
   - Nếu `nums[mid] == x`: gán `hasFloor = true, floorVal = x, hasCeil = true, ceilVal = x` và trả về `res`.
   - Nếu `nums[mid] < x`: cập nhật `hasFloor = true, floorVal = nums[mid]`, đặt `left = mid + 1`.
   - Nếu `nums[mid] > x`: cập nhật `hasCeil = true, ceilVal = nums[mid]`, đặt `right = mid - 1`.
4. **Bước 4:** Khi vòng lặp kết thúc, trả về `res`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — chỉ sử dụng một lần tìm kiếm nhị phân, mỗi bước giảm một nửa kích thước vùng tìm kiếm.
- **Độ phức tạp không gian:** `O(1)` — chỉ dùng các biến con trỏ `left`, `right`, `mid` và cấu trúc kết quả cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | `x` nằm giữa hai phần tử | `nums = [1, 4, 6, 8, 9], x = 5` | `(Floor: 4, Ceil: 6)` |
| 2 | `x` xuất hiện trực tiếp trong mảng | `nums = [1, 4, 6, 8, 9], x = 6` | `(Floor: 6, Ceil: 6)` |
| 3 | Mảng có số âm, `x` nhỏ hơn mọi phần tử | `nums = [-10, -3, 0, 4, 4, 9], x = -15` | `(Floor: None, Ceil: -10)` |
| 4 | `x` lớn hơn mọi phần tử | `nums = [-10, -3, 0, 4, 4, 9], x = 12` | `(Floor: 9, Ceil: None)` |
| 5 | Trường hợp biên: mảng rỗng | `nums = [], x = 5` | `(Floor: None, Ceil: None)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

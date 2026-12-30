# Bài 007: Find index of 0 to replaced to get maximum length sequence of continuous ones (Tìm vị trí số 0 cần thay thế để được dãy số 1 liên tiếp dài nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_007_find_index_of_0_to_replaced_to_get_maximum_length_seque_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `nums` chỉ gồm `0` và `1`. Ta được phép thay thế **tối đa một** phần tử `0` thành `1`. Hãy tìm chỉ số (index) của phần tử `0` cần thay thế để tạo ra dãy các chữ số `1` liên tiếp có độ dài lớn nhất.

- **Input:** Mảng nhị phân `nums` có $n$ phần tử thuộc `{0, 1}`.
- **Output:** Chỉ số của phần tử `0` tối ưu cần thay thế; trả về `-1` nếu mảng rỗng hoặc không chứa phần tử `0` nào.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng kỹ thuật **Cửa sổ trượt (Sliding Window)** với bộ nhớ $O(1)$:
- Duy trì một cửa sổ `[left, right]` luôn chứa **đúng một** phần tử `0` (nếu đã gặp số `0`), vị trí của số `0` đó được lưu trong biến `curr_zero`.
- Khi con trỏ phải `right` gặp một số `0` mới, ta thu hẹp biên trái `left` nhảy ngay tới vị trí `curr_zero + 1` (loại bỏ số `0` cũ ra khỏi cửa sổ) và cập nhật `curr_zero = right`.
- Độ dài dãy `1` liên tiếp thu được khi thay thế `nums[curr_zero]` chính là `right - left + 1`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `left = 0`, `curr_zero = -1`, `max_len = 0`, `best_zero_idx = -1`.
2. **Bước 2:** Duyệt con trỏ `right` từ `0` đến `n - 1`:
   - Nếu `nums[right] == 0`: đặt `left = curr_zero + 1` và cập nhật `curr_zero = right`.
   - Nếu `curr_zero != -1`: tính độ dài cửa sổ hiện tại `window_len = right - left + 1`. Nếu `window_len > max_len`, cập nhật `max_len = window_len` và `best_zero_idx = curr_zero`.
3. **Bước 3:** Trả về `best_zero_idx`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì duyệt mảng đúng một lần từ trái sang phải.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng một số lượng biến đếm và chỉ số cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều cụm số 1 xen kẽ 0 | `[0, 0, 1, 0, 1, 1, 1, 0, 1, 1]` | `7` (tạo dãy 6 số `1` từ chỉ số 4 đến 9) |
| 2 | Mảng rỗng (trường hợp biên) | `[]` | `-1` |
| 3 | Mảng chỉ có 1 phần tử `0` | `[0]` | `0` |
| 4 | Mảng toàn số `1` (không có số `0`) | `[1, 1, 1, 1]` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

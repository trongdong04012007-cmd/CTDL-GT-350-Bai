# Bài 258: Find number of 1’s in a sorted binary array (Đếm số lượng số 1 trong mảng nhị phân đã sắp xếp)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_258_find_number_of_1s_in_a_sorted_binary_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `nums` chỉ gồm các giá trị `0` và `1`, đã được sắp xếp theo thứ tự không giảm (các số `0` đứng trước, các số `1` đứng sau). Hãy đếm tổng số phần tử `1` có trong mảng một cách hiệu quả.
- **Input:** Mảng nhị phân `nums` (kích thước `n`) đã sắp xếp tăng dần (`0` trước `1`).
- **Output:** Số lượng số `1` xuất hiện trong `nums`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>`.
- **Ý tưởng giải thuật (Tìm kiếm nhị phân):**
  - Vì mảng đã sắp xếp nên tất cả các số `1` đều nằm liên tiếp ở cuối mảng từ một chỉ số `firstOneIndex` trở đi đến `n - 1`.
  - Ta chỉ cần dùng tìm kiếm nhị phân để tìm vị trí xuất hiện **đầu tiên** của số `1`:
    - Nếu `nums[mid] == 1`, ghi nhận `firstOneIndex = mid` và tiếp tục tìm sang nửa trái `[left, mid - 1]` xem còn số `1` nào đứng trước không.
    - Nếu `nums[mid] == 0`, chắc chắn số `1` đầu tiên chỉ có thể nằm ở nửa phải `[mid + 1, right]`.
  - Sau khi tìm được `firstOneIndex`, số lượng số `1` chính là `n - firstOneIndex` (hoặc `0` nếu không có số `1` nào).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `nums` rỗng thì trả về `0`. Khởi tạo `left = 0`, `right = n - 1`, `firstOneIndex = -1`.
2. **Bước 2:** Trong khi `left <= right`:
   - Tính `mid = left + (right - left) / 2`.
   - Nếu `nums[mid] == 1`: gán `firstOneIndex = mid` và thu hẹp về bên trái `right = mid - 1`.
   - Ngược lại (`nums[mid] == 0`): dịch sang bên phải `left = mid + 1`.
3. **Bước 3:** Nếu `firstOneIndex == -1`, trả về `0`. Ngược lại, trả về `n - firstOneIndex`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — mỗi vòng lặp chia đôi không gian tìm kiếm.
- **Độ phức tạp không gian:** `O(1)` — chỉ sử dụng một số biến nguyên phụ trợ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng hỗn hợp `0` và `1` | `[0, 0, 0, 0, 1, 1, 1]` | `3` |
| 2 | Mảng toàn số `1` | `[1, 1, 1, 1, 1]` | `5` |
| 3 | Mảng toàn số `0` | `[0, 0, 0, 0]` | `0` |
| 4 | Trường hợp biên: mảng rỗng | `[]` | `0` |
| 5 | Trường hợp mảng 2 phần tử | `[0, 1]` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

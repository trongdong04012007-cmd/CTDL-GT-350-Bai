# Bài 259: Find the peak element in an array (Tìm phần tử cực đại trong mảng)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_259_find_the_peak_element_in_an_array_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Một phần tử trong mảng `nums` được gọi là **phần tử cực đại (peak element)** nếu nó lớn hơn hoặc bằng các phần tử kề bên nó:
- Với phần tử biên đầu (`i = 0`), chỉ cần `nums[0] >= nums[1]`.
- Với phần tử biên cuối (`i = n - 1`), chỉ cần `nums[n - 1] >= nums[n - 2]`.
- Với phần tử ở giữa, cần `nums[i] >= nums[i - 1]` và `nums[i] >= nums[i + 1]`.
Hãy tìm chỉ số của một phần tử cực đại bất kỳ trong mảng bằng thuật toán Chia để trị.
- **Input:** Mảng số nguyên `nums` kích thước `n`.
- **Output:** Chỉ số của một phần tử cực đại (hoặc `-1` nếu mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>`.
- **Ý tưởng giải thuật (Chia để trị / Tìm kiếm nhị phân):**
  - Mọi mảng không rỗng đều chắc chắn tồn tại ít nhất một phần tử cực đại.
  - Tại phần tử giữa `mid`:
    - Nếu `nums[mid] < nums[mid + 1]`, dãy đang có xu hướng tăng sang phải. Vì biên phải `nums[n - 1]` không có phần tử kề sau, nửa phải `[mid + 1, right]` chắc chắn chứa ít nhất một đỉnh cực đại.
    - Ngược lại (`nums[mid] >= nums[mid + 1]`), nửa trái `[left, mid]` (bao gồm cả `mid`) chắc chắn chứa ít nhất một đỉnh cực đại.
  - Thu hẹp dần đoạn `[left, right]` cho đến khi `left == right`, phần tử còn lại chính là một cực đại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `nums` rỗng thì trả về `-1`. Khởi tạo `left = 0`, `right = n - 1`.
2. **Bước 2:** Trong khi `left < right`:
   - Tính `mid = left + (right - left) / 2`.
   - Nếu `nums[mid] < nums[mid + 1]`, đặt `left = mid + 1`.
   - Ngược lại, đặt `right = mid`.
3. **Bước 3:** Khi `left == right`, trả về `left`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — ở mỗi bước lặp, khoảng tìm kiếm giảm đi một nửa dựa trên hướng dốc tại `mid`.
- **Độ phức tạp không gian:** `O(1)` — chỉ dùng các biến chỉ số cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có nhiều đỉnh cực đại | `[8, 9, 10, 2, 5, 6]` | `index = 2 (value = 10)` |
| 2 | Mảng tăng nghiêm ngặt (đỉnh ở cuối) | `[1, 2, 3, 4, 5]` | `index = 4 (value = 5)` |
| 3 | Mảng giảm nghiêm ngặt (đỉnh ở đầu) | `[10, 8, 6, 4, 2]` | `index = 0 (value = 10)` |
| 4 | Trường hợp biên: mảng 1 phần tử | `[42]` | `index = 0 (value = 42)` |
| 5 | Trường hợp biên: mảng rỗng | `[]` | `index = -1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

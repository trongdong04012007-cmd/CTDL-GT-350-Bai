# Bài 262: Find Missing Term in a Sequence in log(n) time (Tìm số hạng còn thiếu trong cấp số cộng với độ phức tạp O(log n))

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_262_find_missing_term_in_a_sequence_in_log_n_time_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một dãy số gồm `n` số hạng tạo thành một **cấp số cộng** (có thể tăng dần hoặc giảm dần), trong đó có **đúng 1 số hạng ở giữa** (không phải phần tử đầu và cũng không phải phần tử cuối) bị thiếu. Hãy tìm số hạng bị thiếu đó trong thời gian `O(log n)`.
- **Input:** Mảng số nguyên `nums` (kích thước `n >= 2`) là một cấp số cộng bị thiếu đúng 1 phần tử ở khoảng giữa.
- **Output:** Giá trị số hạng bị thiếu (`long long`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<long long>` nhằm đảm bảo không bị tràn số khi tính hiệu và tích với công sai.
- **Ý tưởng giải thuật (Tìm kiếm nhị phân):**
  - Vì mảng hiện có `n` phần tử và bị thiếu 1 phần tử nằm giữa `nums[0]` và `nums[n - 1]`, dãy đầy đủ ban đầu có `n + 1` phần tử, tương ứng với đúng `n` khoảng cách bằng nhau.
  - Công sai của cấp số cộng được xác định trực tiếp là:
    `diff = (nums[n - 1] - nums[0]) / n`.
  - Tại vị trí giữa `mid` trong đoạn `[left, right]`:
    - Nếu khoảng cách giữa `nums[mid]` và `nums[mid + 1]` khác `diff`, số bị thiếu nằm ngay giữa chúng: `nums[mid] + diff`.
    - Nếu khoảng cách giữa `nums[mid - 1]` và `nums[mid]` khác `diff`, số bị thiếu nằm ngay giữa chúng: `nums[mid - 1] + diff`.
    - Ngược lại, nếu `nums[mid] == nums[0] + mid * diff`, nửa trái `[0..mid]` hoàn chỉnh (chưa bị thiếu), nên số bị thiếu nằm ở nửa phải `[mid + 1, right]`. Nếu không bằng, số bị thiếu nằm ở nửa trái `[left, mid - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `n < 2` thì trả về `0`. Tính công sai `diff = (nums[n - 1] - nums[0]) / n`.
2. **Bước 2:** Khởi tạo `left = 0`, `right = n - 1`.
3. **Bước 3:** Trong khi `left <= right`:
   - Tính `mid = left + (right - left) / 2`.
   - Nếu `mid + 1 < n` và `nums[mid + 1] - nums[mid] != diff`, trả về `nums[mid] + diff`.
   - Nếu `mid - 1 >= 0` và `nums[mid] - nums[mid - 1] != diff`, trả về `nums[mid - 1] + diff`.
   - Nếu `nums[mid] == nums[0] + mid * diff`, đặt `left = mid + 1`; ngược lại đặt `right = mid - 1`.
4. **Bước 4:** Trả về `0` nếu dữ liệu đầu vào không có số thiếu.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(log n)` — mỗi bước tìm kiếm nhị phân kiểm tra trực tiếp hai biên cạnh `mid` và loại bỏ một nửa dãy số còn lại.
- **Độ phức tạp không gian:** `O(1)` — chỉ sử dụng các biến đơn để tính công sai và chỉ số tìm kiếm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cấp số cộng tăng dần, công sai `2` | `[5, 7, 9, 11, 15]` | `13` |
| 2 | Cấp số cộng tăng dần, công sai `3` | `[1, 4, 7, 13, 16]` | `10` |
| 3 | Cấp số cộng giảm dần, công sai `-5` | `[20, 15, 5, 0]` | `10` |
| 4 | Trường hợp biên: dãy 2 phần tử số âm | `[-10, -2]` | `-6` |
| 5 | Thiếu ở nửa đầu của dãy | `[2, 4, 8, 10, 12, 14]` | `6` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

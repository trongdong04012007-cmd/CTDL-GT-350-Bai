# Bài 020: Find the length of smallest subarray whose sum of elements is greater than the given number (Tìm độ dài mảng con ngắn nhất có tổng lớn hơn số cho trước)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_020_find_the_length_of_smallest_subarray_whose_sum_of_eleme_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm $n$ phần tử và một số nguyên `target`.
- **Đầu vào (Input):** Mảng số nguyên `nums` và ngưỡng `target`.
- **Đầu ra (Output):** Độ dài nhỏ nhất của mảng con liên tiếp (khác rỗng) có tổng các phần tử **lớn hơn hẳn** `target` (`sum > target`). Nếu không tồn tại mảng con nào thỏa mãn, trả về `0`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu mảng chỉ chứa các số không âm, ta có thể dùng cửa sổ trượt $\mathcal{O}(n)$ thời gian và $\mathcal{O}(1)$ bộ nhớ. Tuy nhiên, để giải quyết trọn vẹn ngay cả khi mảng có **số âm**, ta sử dụng **Tổng tiền tố (`prefix`)** kết hợp **Hàng đợi hai đầu đơn điệu (`std::deque<int>`)**:
- Mảng con `[j, i - 1]` có tổng là `prefix[i] - prefix[j]`. Ta cần tìm `i - j` nhỏ nhất sao cho `prefix[i] - prefix[j] > target`.
- `std::deque<int> dq` lưu các chỉ số `j` ứng với giá trị `prefix[j]` **tăng nghiêm ngặt**:
  1. Khi `prefix[i] - prefix[dq.front()] > target`, ta cập nhật `minLen = min(minLen, i - dq.front())` và loại bỏ `dq.front()` vì mọi vị trí `i' > i` sau đó nếu ghép với `dq.front()` chắc chắn chỉ cho đoạn dài hơn.
  2. Khi `prefix[i] <= prefix[dq.back()]`, ta loại bỏ `dq.back()` vì `i` vừa đứng gần các phần tử phía sau hơn, vừa có `prefix[i]` nhỏ hơn hoặc bằng nên luôn tối ưu hơn `dq.back()`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng rỗng (`n == 0`), trả về `0`.
2. **Bước 2:** Tính mảng tổng tiền tố `prefix` kích thước `n + 1` với `prefix[0] = 0` và `prefix[i + 1] = prefix[i] + nums[i]`.
3. **Bước 3:** Khởi tạo `minLen = INT_MAX` và hàng đợi rỗng `dq`.
4. **Bước 4:** Duyệt `i` từ `0` đến `n`:
   - Trong khi `!dq.empty() && prefix[i] - prefix[dq.front()] > target`: cập nhật `minLen = min(minLen, i - dq.front())` rồi `dq.pop_front()`.
   - Trong khi `!dq.empty() && prefix[i] <= prefix[dq.back()]`: gọi `dq.pop_back()`.
   - Thêm `i` vào cuối `dq`.
5. **Bước 5:** Nếu `minLen == INT_MAX`, trả về `0`; ngược lại trả về `minLen`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$, vì mỗi chỉ số từ `0` đến `n` được đưa vào và lấy ra khỏi `deque` tối đa đúng một lần.
- **Độ phức tạp không gian:** $\mathcal{O}(n)$ để lưu mảng `prefix` và hàng đợi `dq`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản với số dương | `nums = [1, 2, 3, 4, 5, 6, 7, 8]`, `target = 20` | `3` (mảng con `[6, 7, 8]` có tổng `21 > 20`) |
| 2 | Một phần tử đơn lẻ đã lớn hơn `target` | `nums = [1, 2, 3, 4, 5, 6, 7, 8]`, `target = 7` | `1` (mảng con `[8]`) |
| 3 | Mảng có chứa số âm | `nums = [2, -1, 3]`, `target = 2` | `1` (mảng con `[3]`) |
| 4 | Không tồn tại mảng con thỏa mãn | `nums = [1, 2, 3, 4]`, `target = 10` | `0` |
| 5 | Trường hợp biên — mảng rỗng | `nums = []`, `target = 5` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 260: Maximum Sum Subarray using Divide & Conquer (Tìm tổng mảng con liên tiếp lớn nhất bằng Chia để trị)

- **Tuần:** Tuần 8 — Divide & Conquer (Chia để trị)
- **Thư mục:** `_260_maximum_sum_subarray_using_divide_conquer_tuan_8_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` (có thể chứa số âm, số `0` và số dương). Hãy tìm tổng lớn nhất của một mảng con liên tiếp khác rỗng bằng phương pháp **Chia để trị (Divide & Conquer)**.
- **Input:** Mảng số nguyên `nums` kích thước `n`.
- **Output:** Giá trị tổng lớn nhất (`long long`) của một mảng con liên tiếp trong `nums` (trả về `0` nếu mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng động `std::vector<int>` và kiểu `long long` cho biến tính tổng để tránh tràn số.
- **Ý tưởng giải thuật (Chia để trị):**
  - Chia đoạn `[left, right]` thành hai nửa `[left, mid]` và `[mid + 1, right]`.
  - Mảng con liên tiếp có tổng lớn nhất chỉ có thể rơi vào một trong 3 trường hợp:
    1. Nằm hoàn toàn ở nửa trái `[left, mid]`.
    2. Nằm hoàn toàn ở nửa phải `[mid + 1, right]`.
    3. Cắt ngang qua điểm giữa `mid` (gồm phần hậu tố tốt nhất của `[left, mid]` kết hợp với phần tiền tố tốt nhất của `[mid + 1, right]`).
  - Tính đệ quy trường hợp 1 và 2, tính tuyến tính trường hợp 3 rồi lấy giá trị lớn nhất trong cả ba.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `nums` rỗng, trả về `0`. Ngược lại gọi hàm đệ quy trên `[0, n - 1]`.
2. **Bước 2 (Điều kiện dừng):** Nếu `left == right`, trả về `nums[left]`.
3. **Bước 3 (Chia):** Tính `mid = left + (right - left) / 2`.
4. **Bước 4 (Trị):**
   - Tính `leftMax = maxSubarraySumHelper(nums, left, mid)`.
   - Tính `rightMax = maxSubarraySumHelper(nums, mid + 1, right)`.
   - Tính `crossMax = maxCrossingSum(nums, left, mid, right)` bằng cách quét từ `mid` về `left` để lấy tổng lớn nhất `bestLeft`, quét từ `mid + 1` đến `right` để lấy tổng lớn nhất `bestRight`, rồi cộng `bestLeft + bestRight`.
5. **Bước 5 (Kết hợp):** Trả về `max(leftMax, rightMax, crossMax)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n log n)` — phương trình truy hồi `T(n) = 2T(n/2) + O(n)` theo Định lý Thợ (Master Theorem) cho kết quả `O(n log n)`.
- **Độ phức tạp không gian:** `O(log n)` — độ sâu của ngăn xếp lời gọi đệ quy là `log2(n)`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng có số dương và âm xen kẽ | `[2, -4, 1, 9, -6, 7, -3]` | `11` |
| 2 | Mảng kinh điển nhiều đoạn âm dương | `[-2, 1, -3, 4, -1, 2, 1, -5, 4]` | `6` |
| 3 | Toàn bộ phần tử là số âm | `[-5, -2, -8, -1, -4]` | `-1` |
| 4 | Trường hợp biên: mảng 1 phần tử | `[7]` | `7` |
| 5 | Trường hợp biên: mảng rỗng | `[]` | `0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

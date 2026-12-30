# Bài #015: Print continuous subarray with maximum sum (In ra mảng con liên tiếp có tổng lớn nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_015_print_continuous_subarray_with_maximum_sum_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử (có thể chứa số âm, số `0` và số dương). Hãy tìm tổng lớn nhất của một mảng con liên tiếp không rỗng và in ra chính mảng con đó.
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n`.
- **Đầu ra (Output):** Tổng lớn nhất `maxSum` và mảng con liên tiếp đạt được tổng đó.

## 2. Ý tưởng & Cấu trúc dữ liệu
Áp dụng **thuật toán Kadane (quy hoạch động tối ưu không gian)** kết hợp lưu chỉ số biên:
- Tại mỗi vị trí `i`, tổng lớn nhất kết thúc tại `i` (`currentSum`) hoặc là bắt đầu mảng con mới từ chính `nums[i]`, hoặc là nối tiếp `nums[i]` vào mảng con kết thúc tại `i - 1`.
- Nếu bắt đầu mảng con mới từ `nums[i]` tốt hơn (`nums[i] > currentSum + nums[i]`), ta cập nhật lại điểm bắt đầu tạm thời `tempStart = i`.
- Mỗi khi `currentSum` vượt qua `maxSum`, ta ghi nhận cặp biên tối ưu `(bestStart, bestEnd) = (tempStart, i)`. Cách khởi tạo từ `nums[0]` giúp xử lý đúng cả trường hợp tất cả phần tử đều âm.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu mảng rỗng (`n == 0`), trả về không hợp lệ.
- **Bước 2:** Khởi tạo `currentSum = nums[0]`, `maxSum = nums[0]`, `tempStart = 0`, `bestStart = 0`, `bestEnd = 0`.
- **Bước 3:** Duyệt `i` từ `1` đến `n - 1`:
  - Nếu `nums[i] > currentSum + nums[i]`, gán `currentSum = nums[i]` và `tempStart = i`; ngược lại cộng dồn `currentSum += nums[i]`.
  - Nếu `currentSum > maxSum`, cập nhật `maxSum = currentSum`, `bestStart = tempStart`, `bestEnd = i`.
- **Bước 4:** Trích xuất và in ra mảng con `nums[bestStart ... bestEnd]` cùng giá trị `maxSum`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Duyệt qua mảng đúng 1 lần.
- **Độ phức tạp không gian:** `O(1)` bộ nhớ phụ để tìm biên `(bestStart, bestEnd)` (chỉ tốn thêm không gian tương ứng kích thước mảng con khi sao chép kết quả để trả về/in ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp kinh điển hỗn hợp âm dương | `[-2, 1, -3, 4, -1, 2, 1, -5, 4]` | `sum = 6, subarray = [4, -1, 2, 1]` |
| 2 | Mảng toàn số âm | `[-8, -3, -6, -2, -5, -4]` | `sum = -2, subarray = [-2]` |
| 3 | Nhiều đoạn dương tách biệt | `[8, -7, -3, 5, 6, -2, 3, -4, 2]` | `sum = 12, subarray = [5, 6, -2, 3]` |
| 4 | Mảng rỗng | `[]` | `Empty input` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài #016: Maximum Sum Circular Subarray (Tổng lớn nhất của mảng con trong mảng vòng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_016_maximum_sum_circular_subarray_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên **vòng** `nums` gồm `n` phần tử (phần tử cuối `nums[n - 1]` được nối tiếp trở lại phần tử đầu `nums[0]`). Hãy tìm tổng lớn nhất có thể của một **mảng con liên tiếp không rỗng** trong mảng vòng này (mỗi vị trí chỉ được chọn tối đa 1 lần).
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n`.
- **Đầu ra (Output):** Tổng lớn nhất tìm được nếu mảng không rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một mảng con liên tiếp tối ưu trên mảng vòng chỉ có thể rơi vào 1 trong 2 trường hợp:
1. **Không vắt qua biên cuối-đầu:** Chính là bài toán mảng con có tổng lớn nhất thông thường (`maxSum`), tìm bằng thuật toán Kadane.
2. **Vắt qua biên cuối-đầu:** Nếu mảng con chọn phần đầu và phần cuối, thì phần **không được chọn** ở giữa tạo thành một mảng con liên tiếp bình thường. Để tổng phần được chọn lớn nhất, phần bỏ đi ở giữa phải có tổng **nhỏ nhất** (`minSum`). Khi đó tổng mảng con vòng là `totalSum - minSum`.
- **Trường hợp biên quan trọng:** Nếu mọi phần tử đều âm (`maxSum < 0`), khi đó `minSum == totalSum` làm cho `totalSum - minSum = 0` (tương ứng mảng con rỗng, không hợp lệ). Do đó khi `maxSum < 0`, đáp án bắt buộc phải là `maxSum`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `n == 0`, trả về không hợp lệ.
- **Bước 2:** Khởi tạo `totalSum = curMax = maxSum = curMin = minSum = nums[0]`.
- **Bước 3:** Duyệt `i` từ `1` đến `n - 1`:
  - Cộng dồn `totalSum += nums[i]`.
  - Cập nhật `curMax = max(nums[i], curMax + nums[i])` và `maxSum = max(maxSum, curMax)`.
  - Cập nhật `curMin = min(nums[i], curMin + nums[i])` và `minSum = min(minSum, curMin)`.
- **Bước 4:** Nếu `maxSum < 0`, trả về `maxSum`. Ngược lại, trả về `max(maxSum, totalSum - minSum)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Tính đồng thời `totalSum`, `maxSum` và `minSum` chỉ trong 1 vòng lặp duy nhất.
- **Độ phức tạp không gian:** `O(1)` — Chỉ sử dụng vài biến vô hướng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mảng con tối ưu vắt qua biên | `[2, 1, -5, 4, -3, 1, -3, 4, -1]` | `6` (`[4, -1, 2, 1]`) |
| 2 | Mảng vòng tổng lớn | `[8, -8, 9, -9, 10, -11, 12]` | `22` (`12 + 8 - 8 + 9 - 9 + 10`) |
| 3 | Mảng toàn số âm | `[-3, -2, -5]` | `-2` |
| 4 | Mảng 1 phần tử | `[5]` | `5` |
| 5 | Mảng rỗng | `[]` | `Empty input` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

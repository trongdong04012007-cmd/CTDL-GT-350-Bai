# Bài #014: Find maximum difference between two elements in the array by satisfying given constraints (Tìm hiệu lớn nhất giữa hai phần tử thỏa mãn phần tử nhỏ đứng trước phần tử lớn)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_014_find_maximum_difference_between_two_elements_in_the_arr_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` gồm `n` phần tử. Hãy tìm giá trị lớn nhất của biểu thức `nums[j] - nums[i]` sao cho chỉ số `j > i` (phần tử bị trừ đứng trước phần tử trừ trong mảng).
- **Đầu vào (Input):** Mảng số nguyên `nums` kích thước `n`.
- **Đầu ra (Output):** Hiệu `nums[j] - nums[i]` lớn nhất nếu `n >= 2`; ngược lại báo không hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để tối đa hóa `nums[j] - nums[i]` với một chỉ số `j` cố định (`j > i`), ta cần chọn `nums[i]` nhỏ nhất có thể trong đoạn `[0 ... j - 1]`.
- Duyệt mảng một lần từ trái sang phải, duy trì hai biến:
  - `minSoFar`: giá trị nhỏ nhất đã gặp trước vị trí `j`.
  - `maxDiff`: hiệu lớn nhất tìm được tính đến vị trí `j`.
- Không cần dùng thêm cấu trúc dữ liệu mảng phụ nào.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu `n < 2`, không tồn tại cặp `(i, j)` thỏa `i < j`, trả về không hợp lệ.
- **Bước 2:** Khởi tạo `minSoFar = nums[0]` và `maxDiff = nums[1] - nums[0]`.
- **Bước 3:** Duyệt `j` từ `1` đến `n - 1`:
  - Tính `currentDiff = nums[j] - minSoFar`.
  - Nếu `currentDiff > maxDiff`, cập nhật `maxDiff = currentDiff`.
  - Nếu `nums[j] < minSoFar`, cập nhật `minSoFar = nums[j]`.
- **Bước 4:** Trả về `maxDiff`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(n)` — Chỉ cần một vòng lặp duyệt qua mảng từ trái sang phải.
- **Độ phức tạp không gian:** `O(1)` — Chỉ sử dụng các biến đơn giản (`minSoFar`, `maxDiff`, `currentDiff`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `[2, 7, 9, 5, 1, 3, 5]` | `7` (`9 - 2`) |
| 2 | Mảng giảm dần (hiệu âm) | `[10, 8, 5, 2]` | `-2` (`8 - 10`) |
| 3 | Mảng có số âm và số dương | `[-5, -1, -8, 4, -2]` | `12` (`4 - (-8)`) |
| 4 | Mảng có 1 phần tử | `[5]` | `Invalid (n < 2)` |
| 5 | Mảng rỗng | `[]` | `Invalid (n < 2)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

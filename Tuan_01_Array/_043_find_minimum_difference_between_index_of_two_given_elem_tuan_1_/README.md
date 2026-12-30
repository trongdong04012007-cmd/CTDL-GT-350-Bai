# Bài 043: Find minimum difference between index of two given elements present in the array (Tìm khoảng cách chỉ số nhỏ nhất giữa hai phần tử cho trước trong mảng)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_043_find_minimum_difference_between_index_of_two_given_elem_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `nums` và hai số nguyên `x`, `y`. Hãy tìm hiệu chỉ số nhỏ nhất (`|i - j|`) giữa một vị trí `i` có `nums[i] == x` và một vị trí `j` (`j != i`) có `nums[j] == y`. Nếu không tồn tại cặp chỉ số hợp lệ (ví dụ một trong hai giá trị không có mặt trong mảng), trả về `-1`.

- **Input:** Mảng số nguyên `nums`, hai số nguyên `x` và `y`.
- **Output:** Số nguyên biểu diễn khoảng cách chỉ số nhỏ nhất giữa `x` và `y` (hoặc `-1` nếu không tồn tại).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta chỉ cần duyệt tuyến tính mảng một lần từ trái sang phải và ghi nhớ **vị trí xuất hiện gần nhất** của `x` (`xIndex`) và của `y` (`yIndex`):
- Khi gặp `nums[i] == x`: khoảng cách gần nhất tính đến `i` với một phần tử `y` đứng trước đó chính là `i - yIndex` (nếu `yIndex != -1`).
- Khi gặp `nums[i] == y`: khoảng cách gần nhất tính đến `i` với một phần tử `x` đứng trước đó chính là `i - xIndex` (nếu `xIndex != -1`).
- Trường hợp đặc biệt khi `x == y`: mỗi lần gặp giá trị `x`, ta cập nhật khoảng cách `i - xIndex` (nếu `xIndex != -1`) trước khi gán `xIndex = i`.
- **Cấu trúc dữ liệu:** Không cần cấu trúc dữ liệu phụ trợ ngoài các biến nguyên (`xIndex`, `yIndex`, `minDiff`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `xIndex = -1`, `yIndex = -1`, `minDiff = INT_MAX`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1`:
   - Nếu `nums[i] == x`:
     - Nếu `x == y`: nếu `xIndex != -1`, cập nhật `minDiff = min(minDiff, i - xIndex)`; sau đó gán `xIndex = i`.
     - Nếu `x != y`: gán `xIndex = i`; nếu `yIndex != -1`, cập nhật `minDiff = min(minDiff, i - yIndex)`.
   - Ngược lại, nếu `nums[i] == y`:
     - Gán `yIndex = i`; nếu `xIndex != -1`, cập nhật `minDiff = min(minDiff, i - xIndex)`.
3. **Bước 3:** Sau khi kết thúc vòng lặp, nếu `minDiff == INT_MAX` trả về `-1`, ngược lại trả về `minDiff`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số phần tử của mảng, vì chỉ duyệt mảng đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng một số lượng hằng số các biến lưu chỉ số và kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản xuất hiện nhiều lần | `nums = [1, 3, 5, 4, 8, 2, 4, 3, 6, 5]`, `x = 3, y = 2` | `2` |
| 2 | Một phần tử không có trong mảng | `nums = [1, 2, 3, 4]`, `x = 2, y = 9` | `-1` |
| 3 | Trường hợp đặc biệt `x == y` | `nums = [4, 1, 4, 2, 4]`, `x = 4, y = 4` | `2` |
| 4 | Mảng có 2 phần tử liền kề | `nums = [1, 5]`, `x = 1, y = 5` | `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 058: Find maximum length sequence of continuous ones (Using Sliding Window) (Tìm dãy số 1 liên tiếp dài nhất bằng kỹ thuật Cửa sổ trượt)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_058_find_maximum_length_sequence_of_continuous_ones_using_s_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `arr` (chỉ gồm `0` và `1`) và một số nguyên không âm `k`. Bạn được phép thay thế tối đa `k` phần tử `0` thành `1`. Hãy tìm độ dài lớn nhất (cùng đoạn chỉ số `[bestStart, bestEnd]`) của dãy các số `1` liên tiếp có thể tạo thành.

- **Input:** Mảng nhị phân `arr` và số nguyên `k` ($k \ge 0$).
- **Output:** Độ dài lớn nhất của dãy số `1` liên tiếp và cặp chỉ số `[bestStart, bestEnd]` tương ứng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Bài toán tương đương với việc tìm đoạn con `[left, right]` dài nhất trong `arr` sao cho số lượng phần tử `0` nằm trong đoạn này **không vượt quá `k`**.
- Ta áp dụng kỹ thuật **Cửa sổ trượt (Sliding Window)** với hai con trỏ `left` và `right` cùng một biến đếm `zeroCount` lưu số lượng số `0` hiện có bên trong cửa sổ `[left, right]`.
- Khi mở rộng `right`, nếu `zeroCount > k`, ta thu hẹp `left` sang phải cho đến khi cửa sổ hợp lệ trở lại (`zeroCount <= k`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `bestStart = -1`, `bestEnd = -1`. Nếu mảng rỗng hoặc `k < 0`, trả về `0`.
2. **Bước 2:** Khởi tạo `left = 0`, `zeroCount = 0`, `maxLen = 0`.
3. **Bước 3:** Duyệt con trỏ `right` từ `0` đến `n - 1`:
   - Nếu `arr[right] == 0`, tăng `zeroCount` thêm `1`.
   - Trong khi `zeroCount > k`: nếu `arr[left] == 0` thì giảm `zeroCount` đi `1`, sau đó tăng `left` lên `1`.
   - Tính độ dài cửa sổ hiện tại `curLen = right - left + 1`. Nếu `curLen > maxLen`, cập nhật `maxLen = curLen`, `bestStart = left`, `bestEnd = right`.
4. **Bước 4:** Kết thúc vòng lặp, trả về `maxLen` (cùng `bestStart`, `bestEnd`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, vì mỗi con trỏ `left` và `right` chỉ di chuyển một chiều từ `0` tới `n - 1` tối đa $n$ bước.
- **Độ phức tạp không gian:** $O(1)$, chỉ sử dụng các biến nguyên đơn giản.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản `k = 2` | `arr = [1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0]`, `k = 2` | `maxLen = 10` (`[0..9]`) |
| 2 | Trường hợp `k = 1` | `arr = [0, 0, 1, 0, 1, 1, 1, 0, 1, 1]`, `k = 1` | `maxLen = 6` (`[4..9]`) |
| 3 | Biên: rỗng, toàn `0` (`k=0`), toàn `1` (`k=1`) | `[]` (`k=1`), `[0,0,0]` (`k=0`), `[1,1,1,1]` (`k=1`) | `0`, `0`, `4` (`[0..3]`) |
| 4 | `k` lớn hơn tổng số lượng số `0` | `arr = [0, 1, 0, 1]`, `k = 5` | `maxLen = 4` (`[0..3]`) |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

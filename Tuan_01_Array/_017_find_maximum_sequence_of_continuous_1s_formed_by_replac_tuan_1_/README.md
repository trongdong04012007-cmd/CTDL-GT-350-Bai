# Bài 017: Find maximum sequence of continuous 1’s formed by replacing at-most k zeroes by ones (Tìm dãy số 1 liên tiếp dài nhất khi thay thế tối đa k số 0 thành 1)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_017_find_maximum_sequence_of_continuous_1s_formed_by_replac_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `nums` chỉ gồm các phần tử `0` và `1`, cùng một số nguyên không âm `k`.
- **Đầu vào (Input):** Mảng số nguyên `nums` có kích thước $n$ và số nguyên `k` (số lượng tối đa chữ số `0` được phép đổi thành `1`).
- **Đầu ra (Output):** Độ dài lớn nhất của dãy con liên tiếp chỉ chứa toàn số `1` sau khi thay thế tối đa `k` số `0` thành `1`, kèm theo cặp chỉ số `[startIdx, endIdx]` của dãy con đó (trả về `0` và `[-1, -1]` nếu không có dãy hợp lệ hoặc mảng rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán có thể được đưa về dạng: **Tìm đoạn con liên tiếp dài nhất chứa không quá `k` số `0`**.
Ta sử dụng kỹ thuật **Cửa sổ trượt (Sliding Window)** với hai con trỏ `left` và `right` trên mảng `std::vector<int>`:
- Con trỏ `right` mở rộng cửa sổ về bên phải qua từng phần tử.
- Biến `zeroCount` đếm số lượng chữ số `0` hiện có bên trong đoạn `[left, right]`.
- Khi `zeroCount > k`, cửa sổ hiện tại không hợp lệ, nên ta dịch `left` sang phải cho tới khi số lượng số `0` giảm xuống $\le k$.
- Tại mỗi bước hợp lệ, độ dài đoạn `[left, right]` là `right - left + 1`, dùng để cập nhật độ dài lớn nhất và vị trí biên tương ứng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu mảng rỗng hoặc `k < 0`, trả về độ dài `0` và cặp chỉ số `[-1, -1]`.
2. **Bước 2:** Khởi tạo `left = 0`, `zeroCount = 0`, `maxLength = 0`, `startIdx = -1`, `endIdx = -1`.
3. **Bước 3:** Duyệt `right` từ `0` đến `n - 1`:
   - Nếu `nums[right] == 0`, tăng `zeroCount` thêm `1`.
   - Trong khi `zeroCount > k`: nếu `nums[left] == 0` thì giảm `zeroCount` đi `1`, sau đó tăng `left` lên `1`.
   - Tính độ dài hiện tại `currentLen = right - left + 1`. Nếu `currentLen > maxLength`, cập nhật `maxLength = currentLen`, `startIdx = left`, `endIdx = right`.
4. **Bước 4:** Trả về kết quả gồm `maxLength`, `startIdx`, `endIdx`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số phần tử của mảng, vì cả hai con trỏ `left` và `right` đều chỉ di chuyển tiến lên tối đa $n$ lần.
- **Độ phức tạp không gian:** $\mathcal{O}(1)$ do chỉ sử dụng một vài biến đếm và chỉ số phụ cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản với mảng nhị phân và `k = 2` | `nums = [1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0]`, `k = 2` | `length = 10`, `range = [0, 9]` |
| 2 | Trường hợp `k = 0` (không thay thế số `0`) | `nums = [1, 1, 0, 1, 1, 1, 0, 1]`, `k = 0` | `length = 3`, `range = [3, 5]` |
| 3 | Mảng chỉ gồm các số `0` với `k = 1` | `nums = [0, 0, 0]`, `k = 1` | `length = 1`, `range = [0, 0]` |
| 4 | Trường hợp biên — mảng rỗng | `nums = []`, `k = 2` | `length = 0`, `range = [-1, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

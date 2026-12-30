# Bài 059: Find maximum length sequence of continuous ones (Tìm dãy số 1 liên tiếp có độ dài lớn nhất)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_059_find_maximum_length_sequence_of_continuous_ones_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng nhị phân `arr` gồm các phần tử `0` và `1`, cùng số nguyên không âm `k` là số lượng số `0` tối đa được phép thay thế thành `1`. Hãy tìm độ dài lớn nhất (và đoạn chỉ số `[startIndex, endIndex]`) của dãy con liên tiếp chỉ gồm toàn số `1` có thể tạo thành.

- **Input:** Mảng số nguyên `arr` chỉ gồm `0` và `1`, và số nguyên `k >= 0` (khi `k = 0`, bài toán trở thành tìm dãy số `1` liên tiếp dài nhất nguyên bản; khi `k = 1`, cho phép thay tối đa một số `0`).
- **Output:** Độ dài lớn nhất `maxLength` cùng chỉ số bắt đầu và kết thúc của dãy con đạt được độ dài đó.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán được giải tối ưu bằng kỹ thuật **Cửa sổ trượt (Sliding Window)** trên mảng động `std::vector<int>`:
- Duy trì một cửa sổ `[left, right]` luôn hợp lệ, tức là số lượng phần tử `0` bên trong cửa sổ (`zeroCount`) không vượt quá `k`.
- Mở rộng `right` từng bước về bên phải; nếu `arr[right] == 0` thì tăng `zeroCount`.
- Khi `zeroCount > k`, dịch `left` sang phải cho đến khi `zeroCount <= k` trở lại.
- Mỗi bước cập nhật độ dài lớn nhất `right - left + 1` và lưu lại biên `[bestStart, bestEnd]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu mảng rỗng hoặc `k < 0`, trả về `{0, -1, -1}`.
2. **Bước 2:** Khởi tạo `left = 0`, `zeroCount = 0`, `bestLen = 0`, `bestStart = -1`, `bestEnd = -1`.
3. **Bước 3:** Duyệt `right` từ `0` đến `n - 1`:
   - Nếu `arr[right] == 0`, tăng `zeroCount` lên `1`.
   - Trong khi `zeroCount > k`: nếu `arr[left] == 0` thì giảm `zeroCount`, sau đó tăng `left` lên `1`.
   - Tính độ dài cửa sổ hiện tại `currentLen = right - left + 1`. Nếu `currentLen > bestLen`, cập nhật `bestLen = currentLen`, `bestStart = left`, `bestEnd = right`.
4. **Bước 4:** Trả về kết quả `{bestLen, bestStart, bestEnd}`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của mảng, vì cả hai con trỏ `left` và `right` đều chỉ di chuyển tiến tối đa $n$ lần.
- **Độ phức tạp không gian:** $O(1)$ do chỉ sử dụng một số biến đếm và chỉ số phụ trợ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản với `k = 1` | `arr = [1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0]`, `k = 1` | `maxLength = 7` (đoạn `[3..9]`) |
| 2 | Mở rộng với `k = 2` | `arr = [1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 0, 0]`, `k = 2` | `maxLength = 10` (đoạn `[0..9]`) |
| 3 | Không thay `0` (`k = 0`) & mảng toàn `0` | `arr1 = [0, 1, 1, 1, 0, 1, 1, 0]`, `k = 0`; `arr2 = [0, 0, 0, 0]`, `k = 0` | `3`, `0` |
| 4 | Trường hợp biên (mảng rỗng, 1 phần tử) | `[]`, `k = 1`; `[0]`, `k = 1` | `0`, `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

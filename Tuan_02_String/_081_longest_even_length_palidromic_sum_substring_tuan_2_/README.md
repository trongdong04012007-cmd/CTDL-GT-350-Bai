# Bài 081: Longest even length palidromic sum substring (Chuỗi con độ dài chẵn dài nhất có tổng hai nửa bằng nhau)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_081_longest_even_length_palidromic_sum_substring_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi chỉ gồm các chữ số từ `'0'` đến `'9'`. Hãy tìm độ dài lớn nhất của một chuỗi con liên tiếp có độ dài chẵn sao cho tổng các chữ số ở nửa đầu bằng tổng các chữ số ở nửa sau. Nếu không tồn tại chuỗi con nào như vậy, trả về `0`.

- **Đầu vào (Input):** Chuỗi ký tự số `digits`.
- **Đầu ra (Output):** Số nguyên biểu thị độ dài lớn nhất của chuỗi con thỏa mãn.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Mở rộng từ tâm (Expand Around Center):** Mọi chuỗi con có độ dài chẵn $2k$ đều được xác định duy nhất bởi cặp chỉ số tâm `(i, i + 1)` ở chính giữa.
- Với mỗi tâm `i` từ `0` đến `n - 2`, ta đặt hai con trỏ `left = i`, `right = i + 1` và duy trì hai biến cộng dồn `leftSum`, `rightSum` trong khi mở rộng dần về hai phía. Cách làm này tránh được việc cấp phát bảng quy hoạch động $O(N^2)$ mà chỉ tốn $O(1)$ bộ nhớ phụ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Gán `maxLen = 0` và `n = digits.size()`.
2. **Bước 2 (Duyệt mọi tâm chẵn `i` từ `0` đến `n - 2`):**
   - Đặt `left = i`, `right = i + 1`, `leftSum = 0`, `rightSum = 0`.
3. **Bước 3 (Mở rộng sang hai phía):** Khi `left >= 0` và `right < n`:
   - Cộng `digits[left] - '0'` vào `leftSum` và `digits[right] - '0'` vào `rightSum`.
   - Nếu `leftSum == rightSum`, cập nhật `maxLen = max(maxLen, right - left + 1)`.
   - Giảm `left` đi 1 và tăng `right` lên 1.
4. **Bước 4 (Trả về kết quả):** Trả về `maxLen`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N^2)$, với $N$ là độ dài chuỗi (có $N - 1$ tâm, mỗi tâm mở rộng tối đa $N / 2$ bước).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng một vài biến nguyên cố định.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản (`"5380"` có $5+3 = 8+0$) | `"1538023"` | `4` |
| 2 | Toàn bộ chuỗi thỏa mãn | `"123123"` | `6` |
| 3 | Biên - chuỗi rỗng, 1 chữ số, không thỏa mãn | `""`, `"9"`, `"1234"` | `0`, `0`, `0` |
| 4 | Đặc biệt - toàn chữ số trùng nhau | `"0000"` | `4` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 067: Longest Palindromic Substring (Non-DP Space Optimized Solution) (Chuỗi con đối xứng dài nhất — Giải pháp tối ưu bộ nhớ không dùng Quy hoạch động)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_067_longest_palindromic_substring_non_dp_space_optimized_so_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $n$. Hãy tìm chuỗi con liên tiếp đối xứng (palindromic substring) dài nhất bên trong `s`. Yêu cầu cài đặt giải pháp **không dùng bảng Quy hoạch động (Non-DP)** nhằm tối ưu bộ nhớ phụ xuống $O(1)$.

**Đầu vào (Input):** Chuỗi ký tự `s`.  
**Đầu ra (Output):** Một chuỗi con liên tiếp của `s` đối xứng và có độ dài lớn nhất.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu dùng Quy hoạch động (DP), ta cần một bảng $n \times n$ tốn $O(n^2)$ bộ nhớ.
- Thay vào đó, ta dùng kỹ thuật **Mở rộng quanh tâm (Expand Around Center)**:
  - Mọi chuỗi đối xứng đều đối xứng qua một tâm. Có tất cả $2n - 1$ tâm khả dĩ trong chuỗi độ dài $n$:
    - $n$ tâm cho chuỗi đối xứng độ dài **lẻ** (tâm là chính ký tự `s[i]`).
    - $n - 1$ tâm cho chuỗi đối xứng độ dài **chẵn** (tâm nằm giữa `s[i]` và `s[i + 1]`).
  - Tại mỗi tâm, dùng hai con trỏ `left`, `right` mở rộng sang hai phía khi `s[left] == s[right]` và chỉ lưu lại vị trí bắt đầu `bestStart` cùng độ dài lớn nhất `bestLen`. Không cần cấp phát mảng phụ nào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Xử lý biên):** Nếu `s.size() <= 1`, trả về chính chuỗi `s`.
2. **Bước 2 (Khởi tạo kết quả):** Đặt `bestStart = 0`, `bestLen = 1` (mọi chuỗi khác rỗng luôn có ít nhất palindrome độ dài 1).
3. **Bước 3 (Duyệt mọi tâm):** Với mỗi chỉ số `i` từ `0` đến `n - 1`:
   - Gọi `expandAroundCenter(s, i, i, bestStart, bestLen)` để xét palindrome độ dài lẻ.
   - Gọi `expandAroundCenter(s, i, i + 1, bestStart, bestLen)` để xét palindrome độ dài chẵn.
   - Trong `expandAroundCenter`, lặp khi `left >= 0`, `right < n` và `s[left] == s[right]`: cập nhật `bestLen` và `bestStart` nếu `right - left + 1 > bestLen`, rồi dịch `left--`, `right++`.
4. **Bước 4 (Trả kết quả):** Trả về `s.substr(bestStart, bestLen)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n^2)$. Có $2n - 1$ tâm và mỗi tâm mở rộng tối đa $O(n)$ bước.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (chỉ dùng các biến nguyên `left`, `right`, `bestStart`, `bestLen`, không tính chuỗi kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Palindrome độ dài lẻ ở giữa | `"bananas"` | `"anana"` |
| 2 | Palindrome độ dài chẵn | `"forgeeksskeegfor"` | `"geeksskeeg"` |
| 3 | Chuỗi rỗng và 1 ký tự | `""`, `"x"` | `""`, `"x"` |
| 4 | Không có ký tự trùng lặp | `"abcdef"` | `"a"` (độ dài 1) |
| 5 | Toàn bộ ký tự giống nhau | `"aaaa"` | `"aaaa"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

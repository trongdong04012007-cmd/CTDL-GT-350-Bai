# Bài 110: Replace all non-overlapping occurrences of the pattern (Thay thế tất cả các lần xuất hiện không chồng chéo của mẫu)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_110_replace_all_non_overlapping_occurrences_of_the_pattern_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi nguồn `str`, một chuỗi mẫu `pattern`, và một ký tự thay thế `ch`. Hãy thay thế **tất cả các lần xuất hiện không chồng chéo (non-overlapping)** của `pattern` trong `str` (duyệt từ trái sang phải theo thứ tự tham lam) bằng ký tự `ch`.
- **Đầu vào:** Chuỗi `str` (độ dài $n$), chuỗi `pattern` (độ dài $m$), và ký tự `ch`.
- **Đầu ra:** Chuỗi mới sau khi đã thay thế các đoạn khớp `pattern` không chồng chéo bằng `ch`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Thuật toán KMP (Knuth-Morris-Pratt):** Nếu so khớp ngây thơ, độ phức tạp trong trường hợp xấu nhất là $O(n \cdot m)$. Sử dụng mảng tiền tố **LPS (Longest Prefix Suffix)** giúp đạt độ phức tạp tuyến tính $O(n + m)$.
- **Đảm bảo tính không chồng chéo:** Khi chỉ số trên `pattern` đạt `j == m` (tìm thấy trọn vẹn một `pattern`), ta ghi `ch` vào chuỗi kết quả `result` và đặt lại `j = 0` thay vì `j = lps[j - 1]`. Nhờ vậy, bước tiếp theo chỉ bắt đầu tìm từ vị trí ngay sau đoạn vừa thay thế.
- Khi không khớp tại `j > 0`, phần tiền tố độ dài `j - lps[j - 1]` chắc chắn không thuộc đoạn khớp hiện tại nên được đẩy ra `result` trước khi lùi `j` về `lps[j - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `pattern` rỗng hoặc `str.length() < pattern.length()`, trả về nguyên bản `str`.
2. **Bước 2:** Tiền xử lý xây dựng mảng `lps` kích thước $m$ cho `pattern`.
3. **Bước 3:** Duyệt `i` trên `str` và `j` trên `pattern`:
   - Nếu `str[i] == pattern[j]`, tăng cả `i` và `j`. Khi `j == m`, thêm `ch` vào `result` và đặt lại `j = 0`.
   - Nếu không khớp và `j > 0`: xuất `j - lps[j - 1]` ký tự đầu của `pattern` vào `result`, sau đó cập nhật `j = lps[j - 1]`.
   - Nếu không khớp và `j == 0`: thêm `str[i]` vào `result` và tăng `i`.
4. **Bước 4:** Sau vòng lặp, nếu `j > 0` (còn phần khớp dở dang ở cuối chuỗi), chép `j` ký tự đầu của `pattern` vào `result` và trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + m)$ với $n = |\text{str}|$ và $m = |\text{pattern}|$. Việc xây dựng mảng LPS mất $O(m)$ và quá trình quét chuỗi mất $O(n)$.
- **Độ phức tạp không gian:** $O(n + m)$ cho mảng `lps` ($O(m)$) và chuỗi kết quả ($O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều lần xuất hiện mẫu | `("ABCABCXABC", "ABC", '@')` | `"@@X@"` |
| 2 | Mẫu có khả năng chồng chéo | `("AAAA", "AA", 'X')` | `"XX"` |
| 3 | Chọn khớp trái nhất không chồng chéo | `("ABABA", "ABA", 'X')` | `"XBA"` |
| 4 | Không tìm thấy mẫu | `("HELLO", "WORLD", '*')` | `"HELLO"` |
| 5 | Mẫu rỗng (trường hợp biên) | `("ABC", "", '#')` | `"ABC"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

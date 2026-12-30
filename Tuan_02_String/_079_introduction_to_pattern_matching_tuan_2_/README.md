# Bài 079: Introduction to Pattern Matching (Giới thiệu về Khớp mẫu chuỗi - Thuật toán KMP)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_079_introduction_to_pattern_matching_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi văn bản `text` độ dài $N$ và một chuỗi mẫu `pattern` độ dài $M$. Hãy tìm tất cả các vị trí bắt đầu (chỉ số 0-based) mà chuỗi `pattern` xuất hiện trong `text` (bao gồm cả các trường hợp xuất hiện chồng lấp nhau).

- **Đầu vào (Input):** Chuỗi `text` và chuỗi `pattern`.
- **Đầu ra (Output):** Mảng các chỉ số bắt đầu của mọi lần `pattern` xuất hiện trong `text` (trả về rỗng nếu `pattern` rỗng hoặc dài hơn `text`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu dùng vét cạn (Naive), mỗi lần không khớp ta phải quay lui con trỏ trên `text`, dẫn đến độ phức tạp $O(N \cdot M)$.
- **Thuật toán Knuth-Morris-Pratt (KMP):** Tiền xử lý `pattern` bằng mảng `lps` (Longest Proper Prefix which is also Suffix) độ dài $M$, trong đó `lps[i]` là độ dài tiền tố thực sự dài nhất của `pattern[0..i]` đồng thời là hậu tố của nó. Nhờ mảng `lps`, khi gặp ký tự không khớp, con trỏ trên `text` không bao giờ lùi lại mà chỉ nhảy con trỏ trên `pattern` về `lps[j - 1]`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên):** Nếu `pattern` rỗng hoặc `pattern.size() > text.size()`, trả về mảng kết quả rỗng.
2. **Bước 2 (Xây dựng mảng LPS):** Dùng hai chỉ số `len = 0` và `i = 1` duyệt qua `pattern` để tính `lps[0..M-1]`.
3. **Bước 3 (Khớp chuỗi trên `text`):** Dùng `i` (trên `text`) và `j` (trên `pattern`):
   - Nếu `text[i] == pattern[j]`, tăng cả `i` và `j`.
   - Khi `j == M`, ghi nhận vị trí khớp `i - j` vào kết quả và cập nhật `j = lps[j - 1]` để tiếp tục tìm các vị trí chồng lấp.
   - Nếu không khớp khi `i < N`, đặt `j = lps[j - 1]` (nếu `j > 0`) hoặc tăng `i` (nếu `j == 0`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N + M)$, trong đó $O(M)$ để xây dựng mảng `lps` và $O(N)$ để quét chuỗi `text`.
- **Độ phức tạp không gian:** $O(M)$ cho mảng `lps` (không tính mảng lưu kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản - khớp mẫu phức tạp | `text = "ABABDABACDABABCABAB"`, `pattern = "ABABCABAB"` | `[10]` |
| 2 | Đặc biệt - các lần khớp chồng lấp | `text = "AAAAA"`, `pattern = "AA"` | `[0, 1, 2, 3]` |
| 3 | Biên - mẫu dài hơn văn bản / mẫu rỗng | `text = "ABC"`, `pattern = "ABCD"` và `""` | `[]` và `[]` |
| 4 | Không tìm thấy mẫu | `text = "HELLO WORLD"`, `pattern = "XYZ"` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 103: Implementation of KMP Algorithm in C, C++ and Java (Cài đặt thuật toán Knuth-Morris-Pratt tìm kiếm chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_103_implementation_of_kmp_algorithm_in_c_cpp_and_java_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi: văn bản `txt` có độ dài $N$ và mẫu cần tìm `pat` có độ dài $M$. Yêu cầu tìm tất cả các chỉ số bắt đầu (0-based) mà tại đó `pat` xuất hiện trong `txt` (bao gồm cả các lần xuất hiện gối đầu nhau).
- **Input:** Chuỗi văn bản `txt` và chuỗi mẫu `pat`.
- **Output:** Danh sách `std::vector<int>` chứa mọi vị trí `pat` xuất hiện trong `txt` (trả về danh sách rỗng nếu `pat` rỗng hoặc không tìm thấy).

*(Ghi chú: Đề bài gốc đề cập đến C, C++ và Java; trong bài làm này thuật toán được cài đặt chuẩn mực bằng C++11.)*

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán ngây thơ (Naive) tốn $O(N \cdot M)$ vì khi gặp ký tự không khớp, con trỏ trên `txt` phải quay lui lại từ đầu. Thuật toán **KMP (Knuth-Morris-Pratt)** khắc phục điều này bằng cách không bao giờ cho con trỏ `i` trên `txt` đi lùi:
- Sử dụng mảng tiền xử lý **LPS (Longest Proper Prefix which is also Suffix)** có độ dài $M$: `lps[k]` lưu độ dài tiền tố thực sự dài nhất của `pat[0..k]` đồng thời cũng là hậu tố của `pat[0..k]`.
- Khi xảy ra mismatch ở `pat[j] != txt[i]` (với `j > 0`), thay vì bắt đầu lại từ `j = 0`, ta nhảy `j = lps[j - 1]` vì đoạn `pat[0 .. lps[j-1]-1]` chắc chắn đã khớp ngay trước `txt[i]`.
- **Cấu trúc dữ liệu:** `std::string` cho văn bản và mẫu; `std::vector<int>` cho mảng `lps` và danh sách kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Tiền xử lý mảng `lps`):**
   - Khởi tạo `lps[0] = 0`, `len = 0`, `i = 1`.
   - Nếu `pat[i] == pat[len]`, tăng `len`, gán `lps[i] = len`, tăng `i`.
   - Nếu khác nhau: khi `len != 0`, lùi `len = lps[len - 1]`; ngược lại gán `lps[i] = 0` và tăng `i`.
2. **Bước 2 (Kiểm tra biên):** Nếu `pat` rỗng hoặc `txt.size() < pat.size()`, trả về mảng kết quả rỗng.
3. **Bước 3 (Khớp mẫu trên văn bản):**
   - Duyệt `i` từ `0` đến `N - 1`, `j = 0`.
   - Khi `pat[j] == txt[i]`, tăng cả `i` và `j`.
   - Nếu `j == M`, ghi nhận vị trí khớp `i - j` vào kết quả và cập nhật `j = lps[j - 1]` để tìm tiếp các khớp gối đầu.
   - Nếu `i < N` và `pat[j] != txt[i]`: nếu `j != 0` thì lùi `j = lps[j - 1]`, ngược lại tăng `i`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N + M)$, trong đó $O(M)$ để xây dựng mảng `lps` và $O(N)$ để quét toàn bộ chuỗi `txt` (mỗi lần `j` giảm tối đa bằng tổng số lần `j` đã tăng).
- **Độ phức tạp không gian:** $O(M)$ cho mảng `lps` (không tính mảng `matches` lưu đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản & gối đầu (overlapping) | `("ABABDABACDABABCABAB", "ABABCABAB")`, `("AAAAA", "AA")` | `[10]` và `[0, 1, 2, 3]` |
| 2 | Biên: không khớp, mẫu dài hơn văn bản, chuỗi rỗng | `("ABCDEF","XYZ")`, `("AB","ABC")`, `("ABC","")`, `("","A")` | `[]`, `[]`, `[]`, `[]` |
| 3 | Đặc biệt: nhiều vị trí khớp & kiểm tra mảng LPS của `"ABABCABAB"` | `txt = "aabaacaadaabaaba"`, `pat = "aaba"` | `[0, 9, 12]`; LPS = `[0, 0, 1, 2, 0, 1, 2, 3, 4]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

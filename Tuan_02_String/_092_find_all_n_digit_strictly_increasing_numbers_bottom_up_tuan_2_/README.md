# Bài 092: Find all N-digit strictly increasing numbers (Bottom-Up and Top-Down Approach) (Tìm tất cả số có N chữ số tăng nghiêm ngặt theo hướng Bottom-Up và Top-Down)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_092_find_all_n_digit_strictly_increasing_numbers_bottom_up_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên $N$. Hãy tìm tất cả các số có đúng $N$ chữ số (biểu diễn dưới dạng chuỗi) sao cho các chữ số tăng nghiêm ngặt từ trái sang phải ($d_1 < d_2 < \dots < d_N$, với $d_1 \ge 1$).
- **Đầu vào (Input):** Số nguyên $N$.
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa các số $N$ chữ số tăng nghiêm ngặt theo thứ tự tăng dần (nếu $N \le 0$ hoặc $N > 9$, trả về danh sách rỗng `[]` vì chỉ có 9 chữ số từ `1` đến `9`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Mỗi số $N$ chữ số tăng nghiêm ngặt thực chất tương ứng một-một với một tập con gồm $N$ phần tử chọn từ tập $\{1, 2, \dots, 9\}$, nên số lượng kết quả luôn bằng tổ hợp $\binom{9}{N}$.
Ta triển khai đồng thời cả hai phương pháp:
1. **Top-Down (Đệ quy quay lui từ trái sang phải):**
   - Dùng chuỗi `current` xây dựng dần từng chữ số từ vị trí `0` đến `N - 1`, truyền `startDigit` để chữ số sau luôn lớn hơn chữ số trước.
   - Cắt tỉa nhánh: nếu còn `remaining = N - current.size()` vị trí cần điền, chữ số hiện tại tối đa chỉ có thể là `10 - remaining`.
2. **Bottom-Up (Xây dựng lặp từ độ dài 1 lên độ dài $N$):**
   - Khởi tạo danh sách `dp` gồm 9 chuỗi độ dài 1 (`"1"` đến `"9"`).
   - Ở mỗi bước tăng độ dài `len` từ `2` đến `N`, mở rộng mỗi chuỗi trong `dp` bằng cách nối thêm các chữ số lớn hơn chữ số cuối cùng của nó.

## 3. Các bước thực hiện giải thuật
### Hướng Top-Down (Đệ quy)
1. **Bước 1:** Nếu `N <= 0` hoặc `N > 9`, trả về danh sách rỗng.
2. **Bước 2:** Gọi đệ quy với `startDigit = 1` và chuỗi rỗng `current`.
3. **Bước 3:** Nếu `current.size() == N`, thêm `current` vào kết quả và quay lui.
4. **Bước 4:** Duyệt `d` từ `startDigit` đến `10 - (N - current.size())`, thêm ký tự `'0' + d` vào `current`, đệ quy với `startDigit = d + 1`, rồi bỏ ký tự vừa thêm.

### Hướng Bottom-Up (Lặp theo từng mức độ dài)
1. **Bước 1:** Nếu `N <= 0` hoặc `N > 9`, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo `dp = ["1", "2", ..., "9"]`.
3. **Bước 3:** Lặp `len` từ `2` đến `N`:
   - Tạo danh sách tạm `nextDp`.
   - Với mỗi chuỗi trong `dp`, lấy chữ số cuối `lastDigit` và duyệt `d` từ `lastDigit + 1` đến `9`, đưa chuỗi mới `dp[i] + char('0' + d)` vào `nextDp`.
   - Hoán đổi `dp` và `nextDp`.
4. **Bước 4:** Trả về `dp`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left(N \cdot \binom{9}{N}\right)$ cho hướng Top-Down (sinh trực tiếp đúng $\binom{9}{N}$ nghiệm, tối đa $\binom{9}{5} = 126$ chuỗi) và $O\left(\sum_{k=1}^{N} k \cdot \binom{9}{k}\right) = O(1)$ hằng số nhỏ vì $N \le 9$.
- **Độ phức tạp không gian:**
  - *Top-Down:* $O(N)$ không gian ngăn xếp đệ quy (ngoài mảng kết quả kích thước $O\left(N \cdot \binom{9}{N}\right)$).
  - *Bottom-Up:* $O\left(\max_{1 \le k \le N} k \cdot \binom{9}{k}\right)$ cho các lớp trung gian `dp` và `nextDp`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản: 1 chữ số | `N = 1` | `["1", "2", "3", "4", "5", "6", "7", "8", "9"]` |
| 2 | Trường hợp 8 chữ số ($\binom{9}{8} = 9$) | `N = 8` | `["12345678", "12345679", "12345689", "12345789", "12346789", "12356789", "12456789", "13456789", "23456789"]` |
| 3 | Trường hợp đặc biệt: $N = 9$ (duy nhất 1 số) | `N = 9` | `["123456789"]` |
| 4 | Trường hợp biên: $N = 0$ và $N = 10$ | `N = 0` / `N = 10` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

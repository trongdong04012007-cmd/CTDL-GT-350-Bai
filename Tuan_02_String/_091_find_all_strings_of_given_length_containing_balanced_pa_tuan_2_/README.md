# Bài 091: Find all strings of given length containing balanced parentheses (Tìm tất cả chuỗi độ dài cho trước chứa dấu ngoặc cân bằng)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_091_find_all_strings_of_given_length_containing_balanced_pa_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một số nguyên $n$ là độ dài của chuỗi. Hãy sinh ra tất cả các chuỗi có độ dài đúng bằng $n$ chỉ gồm hai ký tự `'('` và `')'` sao cho các dấu ngoặc cân bằng hợp lệ (mỗi dấu mở ngoặc đều có dấu đóng ngoặc tương ứng và không có tiền tố nào có số ngoặc đóng vượt quá số ngoặc mở).
- **Đầu vào (Input):** Số nguyên $n$ (độ dài chuỗi).
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` các chuỗi ngoặc cân bằng độ dài $n$ (nếu $n$ lẻ hoặc $n < 0$, trả về danh sách rỗng `[]`; nếu $n = 0$, trả về `[""]`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Một chuỗi ngoặc cân bằng độ dài $n$ phải có $n$ là số chẵn ($n = 2k$, với $k = n / 2$ cặp ngoặc). Ta sử dụng kỹ thuật **Quay lui (Backtracking)** với chuỗi tạm `current` (`std::string`) và hai bộ đếm:
- `openCount`: số lượng dấu `'('` đã thêm vào chuỗi.
- `closeCount`: số lượng dấu `')'` đã thêm vào chuỗi.
Tại mọi thời điểm, chuỗi chỉ hợp lệ nếu thỏa mãn hai bất biến:
1. `openCount <= n / 2` (tối đa $k$ dấu mở ngoặc).
2. `closeCount <= openCount` (số dấu đóng không bao giờ vượt quá số dấu mở ở mọi tiền tố).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `n < 0` hoặc `n % 2 != 0`, trả về ngay danh sách rỗng vì không thể tạo chuỗi ngoặc cân bằng có độ dài âm hoặc lẻ.
2. **Bước 2:** Đặt `halfLen = n / 2`, khởi tạo chuỗi `current = ""` và gọi hàm quay lui với `openCount = 0`, `closeCount = 0`.
3. **Bước 3:** Điều kiện dừng: khi `openCount == halfLen` và `closeCount == halfLen`, đưa `current` vào danh sách kết quả và quay lui.
4. **Bước 4:** Nếu `openCount < halfLen`, thêm `'('` vào `current`, gọi đệ quy với `(openCount + 1, closeCount)`, sau đó `pop_back()`.
5. **Bước 5:** Nếu `closeCount < openCount`, thêm `')'` vào `current`, gọi đệ quy với `(openCount, closeCount + 1)`, sau đó `pop_back()`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left(n \cdot C_{n/2}\right) = O\left(\frac{4^{n/2}}{\sqrt{n/2}}\right)$, trong đó $C_k = \frac{1}{k+1}\binom{2k}{k}$ là số Catalan thứ $k = n/2$. Thuật toán chỉ sinh đúng các nhánh hợp lệ và mỗi chuỗi hoàn chỉnh mất $O(n)$ để sao chép vào kết quả.
- **Độ phức tạp không gian:**
  - *Lưu trữ kết quả:* $O(n \cdot C_{n/2})$.
  - *Không gian phụ trợ:* $O(n)$ cho độ sâu ngăn xếp đệ quy và chuỗi tạm `current`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (2 cặp ngoặc) | `n = 4` | `["(())", "()()"]` |
| 2 | Trường hợp 3 cặp ngoặc | `n = 6` | `["((()))", "(()())", "(())()", "()(())", "()()()"]` |
| 3 | Trường hợp đặc biệt: độ dài lẻ | `n = 3` | `[]` |
| 4 | Trường hợp biên: độ dài bằng 0 | `n = 0` | `[""]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

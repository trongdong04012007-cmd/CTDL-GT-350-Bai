# Bài 082: Print string in zig-zag form in k rows (In chuỗi theo dạng hình zig-zag trên k hàng)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_082_print_string_in_zig_zag_form_in_k_rows_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` và số nguyên `k` biểu thị số hàng. Hãy viết chuỗi `s` theo đường zig-zag (đi thẳng từ hàng `0` xuống hàng `k - 1`, sau đó đi chéo lên lại hàng `0`, lặp lại cho đến hết chuỗi) rồi đọc lần lượt từng hàng từ trên xuống dưới để tạo thành chuỗi kết quả.

- **Đầu vào (Input):** Chuỗi `s` và số nguyên `k`.
- **Đầu ra (Output):** Chuỗi kết quả sau khi ghép các hàng từ `0` đến `k - 1` (trả về `""` nếu `k <= 0`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Dùng một mảng gồm `k` chuỗi `std::vector<std::string> rows(k)` để lưu các ký tự thuộc từng hàng.
- Duy trì chỉ số hàng hiện tại `curRow` và cờ hướng di chuyển `goingDown`. Mỗi khi chạm biên trên (`curRow == 0`) hoặc biên dưới (`curRow == k - 1`), ta đảo ngược hướng di chuyển.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Xử lý biên):** Nếu `k <= 0`, trả về `""`. Nếu `k == 1` hoặc `k >= s.size()`, đường zig-zag không đổi thứ tự nên trả về trực tiếp `s`.
2. **Bước 2 (Khởi tạo):** Tạo `rows` gồm `k` chuỗi rỗng, đặt `curRow = 0` và `goingDown = false`.
3. **Bước 3 (Phân bổ ký tự vào các hàng):** Với mỗi ký tự `s[i]`:
   - Thêm `s[i]` vào `rows[curRow]`.
   - Nếu `curRow == 0` hoặc `curRow == k - 1`, đảo giá trị `goingDown = !goingDown`.
   - Cập nhật `curRow += (goingDown ? 1 : -1)`.
4. **Bước 4 (Ghép kết quả):** Nối lần lượt `rows[0]` đến `rows[k - 1]` thành chuỗi kết quả và trả về.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$, với $N$ là độ dài chuỗi `s` (duyệt qua mỗi ký tự đúng 1 lần và nối chuỗi 1 lần).
- **Độ phức tạp không gian:** $O(N)$ để lưu $N$ ký tự trong `k` hàng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản với `k = 3` | `s = "THISISHIRING"`, `k = 3` | `"TIRHSSIIGIHN"` |
| 2 | Biên - `k = 1` và `k >= len(s)` | `s = "ABCDE"`, `k = 1` và `k = 10` | `"ABCDE"` và `"ABCDE"` |
| 3 | Đặc biệt - chuỗi rỗng hoặc `k <= 0` | `("", 3)` và `("HELLO", 0)` | `""` và `""` |
| 4 | Cơ bản với `k = 4` | `s = "PAYPALISHIRING"`, `k = 4` | `"PINALSIGYAHRPI"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

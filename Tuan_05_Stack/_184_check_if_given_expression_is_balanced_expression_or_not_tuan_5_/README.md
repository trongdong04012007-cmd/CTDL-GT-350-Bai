# Bài 184: Check if given expression is balanced expression or not (Kiểm tra biểu thức có cân bằng dấu ngoặc hay không)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_184_check_if_given_expression_is_balanced_expression_or_not_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự biểu diễn một biểu thức chứa các loại dấu ngoặc `()`, `[]`, `{}` (và có thể kèm theo các toán hạng, toán tử hoặc khoảng trắng). Yêu cầu kiểm tra xem biểu thức đó có cân bằng dấu ngoặc hay không.

Một biểu thức được gọi là cân bằng khi:
- Mọi dấu ngoặc mở đều có dấu ngoặc đóng tương ứng cùng loại.
- Các cặp dấu ngoặc được đóng mở đúng thứ tự lồng nhau (dấu ngoặc mở sau cùng phải được đóng đầu tiên).

- **Input:** Chuỗi `expr`.
- **Output:** `true` nếu biểu thức cân bằng, ngược lại trả về `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Cấu trúc dữ liệu phù hợp nhất là **Ngăn xếp (Stack)** hoạt động theo nguyên tắc **LIFO** (Last In, First Out):
- Dấu ngoặc mở xuất hiện sau cùng sẽ nằm ở đỉnh ngăn xếp và phải khớp với dấu ngoặc đóng xuất hiện đầu tiên ngay sau đó.
- Các ký tự không phải dấu ngoặc (như chữ cái, chữ số, `+`, `-`, `*`, `/`, khoảng trắng) không ảnh hưởng đến tính cân bằng nên được bỏ qua.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo một ngăn xếp rỗng `st` kiểu `char`.
2. **Bước 2:** Duyệt từng ký tự `ch` trong chuỗi `expr` từ trái sang phải:
   - Nếu `ch` là dấu ngoặc mở (`(`, `[`, `{`), đẩy `ch` vào `st`.
   - Nếu `ch` là dấu ngoặc đóng (`)`, `]`, `}`):
     - Kiểm tra nếu `st` đang rỗng hoặc ký tự đỉnh `st.top()` không khớp cặp với `ch`, trả về `false` ngay lập tức.
     - Ngược lại, lấy phần tử đỉnh ra khỏi ngăn xếp (`st.pop()`).
3. **Bước 3:** Sau khi duyệt hết chuỗi, nếu ngăn xếp `st` rỗng thì trả về `true` (mọi ngoặc mở đã được đóng đủ); ngược lại trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi `expr`, vì mỗi ký tự được duyệt qua đúng một lần và mỗi thao tác `push`/`pop` trên `std::stack` tốn $O(1)$.
- **Độ phức tạp không gian:** $O(n)$ trong trường hợp xấu nhất khi toàn bộ chuỗi chỉ gồm các dấu ngoặc mở được lưu vào ngăn xếp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Biểu thức ngoặc chuẩn nhiều loại lồng nhau | `"{()}[{}]"` | `true` |
| 2 | Biểu thức đại số có toán hạng và toán tử | `"(a + b) * [c - {d / e}]"` | `true` |
| 3 | Thứ tự đóng ngoặc sai (cắt chéo nhau) | `"{[(])}"` | `false` |
| 4 | Chuỗi rỗng | `""` | `true` |
| 5 | Chỉ có dấu ngoặc mở dư thừa | `"((("` | `false` |
| 6 | Chỉ có dấu ngoặc đóng không có ngoặc mở | `")]"` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

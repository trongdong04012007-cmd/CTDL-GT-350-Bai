# Bài 185: Find duplicate parenthesis in an expression (Tìm cặp ngoặc trùng thừa trong biểu thức)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_185_find_duplicate_parenthesis_in_an_expression_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một biểu thức toán học hợp lệ và cân bằng dấu ngoặc tròn `()`. Hãy kiểm tra xem biểu thức đó có chứa cặp ngoặc trùng thừa (duplicate parenthesis) hay không. Một cặp ngoặc bị coi là trùng thừa nếu bên trong nó chỉ bọc trực tiếp một biểu thức đã có cặp ngoặc khác (ví dụ `((x+y))`) hoặc không chứa biểu thức nào (`()`).

- **Input:** Chuỗi `expr` là biểu thức cân bằng.
- **Output:** `true` nếu tồn tại ít nhất một cặp ngoặc trùng thừa, `false` nếu không có.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng **Ngăn xếp (Stack)** lưu các ký tự của biểu thức:
- Khi gặp ký tự khác `')'`, đẩy vào ngăn xếp.
- Khi gặp dấu ngoặc đóng `')'`, ta rút các phần tử trên đỉnh ngăn xếp cho đến khi gặp dấu ngoặc mở `'('` gần nhất và đếm số ký tự nằm bên trong cặp ngoặc này.
- Nếu số ký tự bên trong nhỏ hơn `1` (tức là vừa gặp `')'` đã thấy ngay `'('` ở đỉnh ngăn xếp), điều đó chứng tỏ toàn bộ nội dung của cặp ngoặc này đã được một cặp ngoặc bên trong xử lý hết trước đó (hoặc rỗng) -> tồn tại ngoặc trùng thừa.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo ngăn xếp rỗng `st` kiểu `char`.
2. **Bước 2:** Duyệt từng ký tự `ch` trong `expr`:
   - Nếu `ch != ')'`: đẩy `ch` vào `st`.
   - Nếu `ch == ')'`:
     - Khởi tạo biến đếm `elementsInside = 0`.
     - Lặp khi `st` chưa rỗng và `st.top() != '('`: thực hiện `st.pop()` và tăng `elementsInside`.
     - Nếu `elementsInside < 1`, trả về `true` ngay lập tức (phát hiện ngoặc trùng).
     - Thực hiện `st.pop()` để loại bỏ dấu `'('` tương ứng.
3. **Bước 3:** Kết thúc vòng lặp mà không phát hiện trường hợp trùng nào, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi `expr`, vì mỗi ký tự được đẩy vào và lấy ra khỏi ngăn xếp tối đa một lần.
- **Độ phức tạp không gian:** $O(n)$ trong trường hợp xấu nhất khi các ký tự được lưu trên ngăn xếp trước khi gặp dấu `')'`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cặp ngoặc trùng đơn giản | `"((x+y))"` | `true` |
| 2 | Hai nhóm ngoặc độc lập không trùng | `"(a+b)+(c+d)"` | `false` |
| 3 | Biểu thức lồng phức tạp có ngoặc trùng ở phần tử sau | `"((x+y)+((z)))"` | `true` |
| 4 | Một cặp ngoặc chuẩn | `"(x+y)"` | `false` |
| 5 | Chuỗi rỗng | `""` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

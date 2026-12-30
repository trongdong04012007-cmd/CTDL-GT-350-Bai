# Bài 186: Evaluate given postfix expression (Tính giá trị biểu thức hậu tố)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_186_evaluate_given_postfix_expression_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một biểu thức dạng hậu tố (Postfix / Reverse Polish Notation - RPN) hợp lệ gồm các toán hạng nguyên và các toán tử `+`, `-`, `*`, `/`. Yêu cầu tính giá trị số nguyên của biểu thức đó.

Hỗ trợ cả hai định dạng phổ biến:
- Chuỗi viết liền cho các toán hạng một chữ số (ví dụ `"138*+"`).
- Chuỗi phân tách bằng khoảng trắng cho số nhiều chữ số hoặc số âm (ví dụ `"-10 2 8 * + 3 -"`).

- **Input:** Chuỗi `expr` biểu diễn biểu thức hậu tố hợp lệ.
- **Output:** Giá trị nguyên kết quả của biểu thức.

## 2. Ý tưởng & Cấu trúc dữ liệu
Biểu thức hậu tố không cần dấu ngoặc vì thứ tự ưu tiên được xác định bởi vị trí toán tử đứng sau hai toán hạng của nó. Ta dùng **Ngăn xếp (Stack)** lưu các giá trị số nguyên:
- Khi gặp toán hạng (số), đẩy vào ngăn xếp.
- Khi gặp toán tử, lấy hai toán hạng trên đỉnh ngăn xếp ra: phần tử lấy ra **đầu tiên** là toán hạng bên phải (`rightOperand`), phần tử lấy ra **thứ hai** là toán hạng bên trái (`leftOperand`). Sau đó tính `leftOperand <op> rightOperand` và đẩy kết quả trở lại ngăn xếp.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo ngăn xếp rỗng `st` kiểu `int`.
2. **Bước 2:** Kiểm tra xem biểu thức có chứa khoảng trắng để chọn cách tách token phù hợp (tách theo `std::istringstream` nếu có khoảng trắng, hoặc duyệt từng ký tự nếu viết liền).
3. **Bước 3:** Duyệt lần lượt từng token:
   - Nếu token là số nguyên, chuyển sang `int` và đẩy vào `st`.
   - Nếu token là toán tử (`+`, `-`, `*`, `/`):
     - Pop đỉnh thứ nhất làm `rightOperand`.
     - Pop đỉnh thứ hai làm `leftOperand`.
     - Tính giá trị phép toán `leftOperand <op> rightOperand` và đẩy kết quả vào `st`.
4. **Bước 4:** Sau khi xử lý xong toàn bộ biểu thức, phần tử duy nhất còn lại trên đỉnh `st` chính là kết quả cuối cùng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi biểu thức (hoặc số lượng token), mỗi token được xử lý đúng một lần với các thao tác `push`/`pop` mất $O(1)$.
- **Độ phức tạp không gian:** $O(n)$ để lưu các toán hạng trung gian trong ngăn xếp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Biểu thức viết liền cơ bản (`1 + 3 * 8`) | `"138*+"` | `25` |
| 2 | Biểu thức viết liền có phép chia (`(5 + 4 * 5) / 5`) | `"545*+5/"` | `5` |
| 3 | Biểu thức phân tách khoảng trắng có số âm và số nhiều chữ số | `"-10 2 8 * + 3 -"` | `3` |
| 4 | Trường hợp biên chỉ có một toán hạng | `"7"` | `7` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

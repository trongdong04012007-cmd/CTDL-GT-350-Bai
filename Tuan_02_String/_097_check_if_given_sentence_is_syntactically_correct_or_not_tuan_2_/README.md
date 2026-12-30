# Bài 097: Check if given sentence is syntactically correct or not (Kiểm tra câu có đúng cú pháp hay không)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_097_check_if_given_sentence_is_syntactically_correct_or_not_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự biểu diễn một câu. Hãy kiểm tra xem câu đó có đúng cú pháp theo bộ quy tắc cơ bản sau hay không:
1. Câu phải bắt đầu bằng một chữ cái in hoa (`A`–`Z`).
2. Câu phải kết thúc bằng dấu chấm (`.`) và không có dấu chấm ở giữa câu.
3. Không được có hai khoảng trắng liên tiếp và không có khoảng trắng ngay trước dấu chấm kết thúc.
4. Không được có hai chữ cái in hoa liên tiếp nhau.
5. Chữ cái in hoa chỉ được phép xuất hiện ở đầu câu hoặc ngay sau một khoảng trắng; các ký tự còn lại trong từ chỉ là chữ cái thường (`a`–`z`).

- **Input:** Chuỗi `sentence`.
- **Output:** `true` nếu câu hợp lệ, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta mô hình hóa bài toán bằng **Máy trạng thái hữu hạn (Deterministic Finite Automaton - DFA)** duyệt qua chuỗi đúng một lần:
- Kiểm tra nhanh các điều kiện biên: độ dài $\ge 2$, ký tự đầu tiên là chữ hoa, ký tự cuối cùng là dấu `.`.
- Dùng biến nguyên `prevState` lưu loại ký tự ngay trước đó:
  - `0`: chữ cái in hoa (`A`–`Z`)
  - `1`: khoảng trắng (`' '`)
  - `2`: chữ cái thường (`a`–`z`)
- Ở mỗi ký tự `sentence[i]`, kiểm tra chuyển trạng thái hợp lệ theo bảng luật và cập nhật `prevState`.
- **Cấu trúc dữ liệu:** Chỉ sử dụng biến trạng thái nguyên `prevState` (không cần cấp phát bộ nhớ phụ).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `sentence.size() < 2`, hoặc ký tự đầu không phải chữ hoa, hoặc ký tự cuối không phải `'.'` thì trả về `false`.
2. **Bước 2:** Khởi tạo `prevState = 0` (ứng với chữ cái hoa tại vị trí `0`).
3. **Bước 3:** Duyệt `i` từ `1` đến `n - 1`:
   - Nếu gặp `'.'`: chỉ hợp lệ khi `i == n - 1` và `prevState != 1`.
   - Nếu gặp `' '`: nếu `prevState == 1` (hai dấu cách liên tiếp) thì trả về `false`; ngược lại cập nhật `prevState = 1`.
   - Nếu gặp chữ hoa: nếu `prevState == 0` hoặc `prevState == 2` thì trả về `false`; ngược lại cập nhật `prevState = 0`.
   - Nếu gặp chữ thường: cập nhật `prevState = 2`.
   - Nếu gặp ký tự khác: trả về `false`.
4. **Bước 4:** Khi `i == n - 1` là dấu `'.'` hợp lệ, hàm đã trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là độ dài chuỗi, vì mỗi ký tự được kiểm tra đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng các biến đơn.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Các câu hợp lệ (gồm câu ngắn nhất `"A."`) | `"I love cinema."`, `"The vertex is S."`, `"A."` | `true, true, true` |
| 2 | Vi phạm chữ hoa liên tiếp hoặc chữ hoa sau chữ thường | `"My name is KG."`, `"I lovE cinema."` | `false, false` |
| 3 | Vi phạm khoảng trắng hoặc chuỗi rỗng/chữ đầu thường | `"I love  cinema."`, `"I love cinema ."`, `"hello world."`, `""` | `false, false, false, false` |
| 4 | Dấu chấm giữa câu hoặc thiếu dấu chấm cuối câu | `"GeeksQuiz. is a quiz site."`, `"I love cinema"` | `false, false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

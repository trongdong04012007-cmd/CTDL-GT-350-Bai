# Bài 187: Reverse given text without reversing the individual words (Đảo ngược thứ tự các từ trong chuỗi)

- **Tuần:** Tuần 5 — Stack, String
- **Thư mục:** `_187_reverse_given_text_without_reversing_the_individual_wor_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi văn bản gồm nhiều từ phân tách nhau bởi khoảng trắng. Yêu cầu đảo ngược thứ tự xuất hiện của các từ trong chuỗi nhưng **không** làm đảo ngược các ký tự bên trong từng từ.

- **Input:** Chuỗi `text`.
- **Output:** Chuỗi mới có thứ tự các từ đảo ngược so với chuỗi ban đầu (chuẩn hóa khoảng trắng giữa các từ).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nhờ tính chất vào sau ra trước (**LIFO**) của **Ngăn xếp (Stack)**:
- Khi đọc các từ từ trái sang phải và đẩy lần lượt vào `std::stack<std::string>`, từ đứng cuối cùng sẽ nằm trên đỉnh ngăn xếp.
- Khi lấy các từ ra khỏi ngăn xếp, ta tự động thu được các từ theo thứ tự đảo ngược mà từng từ vẫn giữ nguyên nguyên vẹn nội dung ký tự của nó.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo ngăn xếp rỗng `wordStack` kiểu `std::string` và luồng đọc chuỗi `std::istringstream` từ `text`.
2. **Bước 2:** Đọc từng từ `word` từ luồng (tự động bỏ qua các khoảng trắng thừa) và đẩy `word` vào `wordStack`.
3. **Bước 3:** Khởi tạo chuỗi kết quả `result` rỗng. Lặp khi `wordStack` chưa rỗng:
   - Nối từ ở đỉnh `wordStack.top()` vào `result`.
   - Loại bỏ phần tử đỉnh (`wordStack.pop()`).
   - Nếu ngăn xếp vẫn còn từ tiếp theo, nối thêm một dấu cách `' '`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là độ dài chuỗi `text`, do mỗi ký tự được đọc để tách từ và ghép lại thành chuỗi kết quả một lần.
- **Độ phức tạp không gian:** $O(n)$ để lưu toàn bộ các từ trong `wordStack` và chuỗi kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Câu chuẩn nhiều từ | `"Technical Interview Preparation"` | `"Preparation Interview Technical"` |
| 2 | Chuỗi có nhiều khoảng trắng thừa | `"  Data   Structures and   Algorithms  "` | `"Algorithms and Structures Data"` |
| 3 | Chuỗi chỉ có 1 từ | `"Stack"` | `"Stack"` |
| 4 | Chuỗi rỗng hoặc chỉ chứa khoảng trắng | `""` / `"    "` | `""` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

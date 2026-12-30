# Bài 114: Remove all extra spaces from a string (Xóa tất cả khoảng trắng thừa khỏi chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_114_remove_all_extra_spaces_from_a_string_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có thể chứa các khoảng trắng (`' '`) dư thừa ở đầu chuỗi, cuối chuỗi hoặc nhiều khoảng trắng liên tiếp giữa các từ. Hãy loại bỏ toàn bộ khoảng trắng thừa sao cho:
- Không còn khoảng trắng ở đầu và cuối chuỗi.
- Giữa hai từ liên tiếp chỉ còn đúng một khoảng trắng.

- **Input:** Chuỗi `s` ban đầu.
- **Output:** Chuỗi sau khi đã chuẩn hóa khoảng trắng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì cấp phát chuỗi mới hay tách từ bằng `std::stringstream`, ta sử dụng kỹ thuật **Hai con trỏ tại chỗ (In-place Two Pointers)** trực tiếp trên bộ đệm của `std::string`:
- Con trỏ đọc `readIdx` duyệt qua từng ký tự của chuỗi.
- Con trỏ ghi `writeIdx` ghi đè các ký tự hợp lệ về đầu chuỗi.
- Một biến cờ boolean `needSpace` ghi nhớ rằng ta đã đi qua ít nhất một khoảng trắng sau một từ; chỉ khi gặp ký tự khác khoảng trắng tiếp theo ta mới ghi một dấu `' '` duy nhất, nhờ đó tự động loại bỏ toàn bộ khoảng trắng ở cuối chuỗi.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `writeIdx = 0`, `readIdx = 0`. Tăng `readIdx` để bỏ qua toàn bộ khoảng trắng ở đầu chuỗi.
2. **Bước 2:** Khởi tạo `needSpace = false`. Lặp khi `readIdx < n`:
   - Nếu `s[readIdx] != ' '`:
     - Nếu `needSpace == true`, ghi `s[writeIdx++] = ' '` và đặt lại `needSpace = false`.
     - Ghi `s[writeIdx++] = s[readIdx]`.
   - Ngược lại (gặp `' '`), đặt `needSpace = true`.
   - Tăng `readIdx`.
3. **Bước 3:** Cắt ngắn chuỗi về độ dài thực tế bằng `s.resize(writeIdx)` và trả về `s`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là độ dài chuỗi `s`, do mỗi ký tự chỉ được đọc và ghi tối đa một lần.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (xử lý trực tiếp tại chỗ trên chuỗi, không dùng cấu trúc dữ liệu phụ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Khoảng trắng thừa ở đầu, giữa và cuối | `"   Hello    World   from   C++   "` | `"Hello World from C++"` |
| 2 | Chuỗi toàn khoảng trắng và chuỗi rỗng | `"      "` và `""` | `""` và `""` |
| 3 | Chuỗi 1 từ và chuỗi đã chuẩn hóa sẵn | `"  Algorithm  "` và `"Clean string"` | `"Algorithm"` và `"Clean string"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

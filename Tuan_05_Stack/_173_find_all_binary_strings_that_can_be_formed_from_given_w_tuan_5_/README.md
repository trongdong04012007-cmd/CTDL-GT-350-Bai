# Bài 173: Find all binary strings that can be formed from given wildcard pattern (Tìm tất cả chuỗi nhị phân từ mẫu có ký tự đại diện)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_173_find_all_binary_strings_that_can_be_formed_from_given_w_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi mẫu gồm các ký tự `'0'`, `'1'` và ký tự đại diện `'?'`. Mỗi ký tự `'?'` có thể được thay thế bằng `'0'` hoặc `'1'`. Hãy liệt kê tất cả các chuỗi nhị phân có thể tạo thành từ mẫu đã cho.

- **Đầu vào (Input):** Chuỗi `pattern` gồm `'0'`, `'1'`, `'?'`.
- **Đầu ra (Output):** Danh sách tất cả các chuỗi nhị phân hợp lệ (theo thứ tự từ điển tăng dần).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu mẫu có $k$ ký tự `'?'`, sẽ có tổng cộng $2^k$ chuỗi nhị phân khác nhau.
- Thay vì dùng đệ quy quay lui, ta sử dụng ngăn xếp **`std::stack<std::string>`** để mô phỏng tìm kiếm theo chiều sâu (DFS) khử đệ quy.
- Tại mỗi bước, ta lấy một chuỗi từ đỉnh stack ra, tìm vị trí `'?'` đầu tiên. Nếu không còn `'?'`, đó là một kết quả hoàn chỉnh. Nếu còn `'?'`, ta lần lượt tạo hai nhánh thay bằng `'1'` và `'0'` rồi đẩy vào stack. Đẩy `'1'` trước và `'0'` sau đảm bảo nhánh `'0'` được xử lý trước, giúp kết quả xuất ra đúng theo thứ tự từ điển.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo vector `result` và ngăn xếp `std::stack<std::string> st`, đẩy chuỗi `pattern` ban đầu vào `st`.
2. **Bước 2:** Lặp khi `!st.empty()`:
   - Lấy chuỗi `curr = st.top()` và gọi `st.pop()`.
   - Tìm vị trí xuất hiện đầu tiên của `'?'` trong `curr` (`pos = curr.find('?')`).
   - Nếu `pos == std::string::npos`: thêm `curr` vào `result`.
   - Ngược lại:
     - Gán `curr[pos] = '1'` và đẩy `curr` vào `st`.
     - Gán `curr[pos] = '0'` và đẩy `curr` vào `st`.
3. **Bước 3:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot 2^k)$ với $N$ là độ dài chuỗi và $k$ là số ký tự `'?'`, vì có $2^k$ chuỗi đầu ra và mỗi bước tìm kiếm/sao chép chuỗi tốn $O(N)$.
- **Độ phức tạp không gian:** $O(N \cdot k)$ cho ngăn xếp trong quá trình duyệt DFS (không tính bộ nhớ lưu danh sách kết quả $O(N \cdot 2^k)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mẫu có 2 ký tự `'?'` xen kẽ | `"1?0?"` | `["1000", "1001", "1100", "1101"]` |
| 2 | Mẫu toàn ký tự `'?'` | `"??"` | `["00", "01", "10", "11"]` |
| 3 | Mẫu không có ký tự `'?'` | `"1010"` | `["1010"]` |
| 4 | Chuỗi rỗng | `""` | `[""]` |
| 5 | Mẫu có 3 ký tự `'?'` | `"?1?0?"` | `["01000", "01001", "01100", "01101", "11000", "11001", "11100", "11101"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

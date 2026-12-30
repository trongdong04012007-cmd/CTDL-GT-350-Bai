# Bài 112: Determine if characters of a String follows a specified order or not (Kiểm tra chuỗi có tuân theo thứ tự ký tự cho trước)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_112_determine_if_characters_of_a_string_follows_a_specified_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi nguồn `str` và một chuỗi mẫu `pattern` chứa các ký tự phân biệt xác định thứ tự ưu tiên từ trái sang phải. Hãy kiểm tra xem mọi ký tự của `pattern` khi xuất hiện trong `str` có tuân theo đúng thứ tự tương đối đã định nghĩa trong `pattern` hay không (tức là nếu `x` đứng trước `y` trong `pattern`, không được có ký tự `x` nào xuất hiện sau `y` trong `str`). Các ký tự không nằm trong `pattern` được bỏ qua.
- **Đầu vào:** Chuỗi `str` (độ dài $n$) và chuỗi `pattern` (độ dài $m$).
- **Đầu ra:** `true` nếu các ký tự trong `str` tuân theo đúng thứ tự của `pattern`, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Bảng ánh xạ thứ tự (Lookup Table):** Gán cho mỗi ký tự `pattern[i]` giá trị chỉ số `i` trong mảng tĩnh `order[256]` (các ký tự không có trong `pattern` mang giá trị `-1`).
- **Kiểm tra đơn điệu không giảm:** Khi duyệt `str` từ trái sang phải, chỉ cần theo dõi chỉ số lớn nhất đã gặp `lastOrder`. Nếu gặp ký tự thuộc `pattern` có thứ tự `curOrder < lastOrder`, nghĩa là một ký tự đứng trước trong `pattern` lại xuất hiện sau một ký tự đứng sau -> trả về `false`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo mảng `order[256]` với toàn bộ giá trị `-1`.
2. **Bước 2:** Duyệt `i` từ `0` đến `pattern.length() - 1`, gán `order[(unsigned char)pattern[i]] = i`.
3. **Bước 3:** Khởi tạo `lastOrder = -1` và duyệt từng ký tự `str[i]`:
   - Tra cứu `curOrder = order[(unsigned char)str[i]]`.
   - Nếu `curOrder != -1`:
     - Nếu `curOrder < lastOrder`, trả về `false`.
     - Ngược lại, cập nhật `lastOrder = curOrder`.
4. **Bước 4:** Kết thúc vòng lặp mà không vi phạm thứ tự, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + m)$ với $n = |\text{str}|$ và $m = |\text{pattern}|$, chỉ cần một lượt duyệt qua `pattern` và một lượt qua `str`.
- **Độ phức tạp không gian:** $O(1)$ vì mảng `order[256]` có kích thước cố định cho bảng mã ASCII.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Các ký tự `'e'` đều đứng trước `'l'` | `("Techie Delight", "el")` | `true` |
| 2 | Có ký tự `'e'` xuất hiện sau `'i'` | `("Techie Delight", "ei")` | `false` |
| 3 | Thứ tự `'g'`, `'s'`, `'r'` bị đảo | `("engineers rock", "gsr")` | `false` |
| 4 | Đúng thứ tự `'e'`, `'r'`, `'k'` | `("engineers rock", "erk")` | `true` |
| 5 | `pattern` rỗng (trường hợp biên) | `("hello world", "")` | `true` |
| 6 | `str` rỗng (trường hợp biên) | `("", "abc")` | `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

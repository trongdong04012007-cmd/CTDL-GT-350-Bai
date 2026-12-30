# Bài #076: Find all possible combinations of words formed from mobile keypad (Tìm tất cả tổ hợp từ tạo thành từ bàn phím điện thoại)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_076_find_all_possible_combinations_of_words_formed_from_mob_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi các phím số (từ `'2'` đến `'9'`) trên bàn phím điện thoại di động cổ điển (T9). Quy ước ánh xạ trên từng phím:
- `2`: `"ABC"`, `3`: `"DEF"`, `4`: `"GHI"`, `5`: `"JKL"`, `6`: `"MNO"`, `7`: `"PQRS"`, `8`: `"TUV"`, `9`: `"WXYZ"` (`0` và `1` không có chữ cái tương ứng).
Hãy tìm tất cả các tổ hợp chuỗi chữ cái có thể tạo thành bằng cách chọn lần lượt một chữ cái từ mỗi phím được bấm.
- **Input:** Chuỗi chữ số `digits`.
- **Output:** Danh sách `std::vector<std::string>` chứa mọi tổ hợp chữ cái theo đúng thứ tự. Nếu `digits` rỗng hoặc chứa ký tự không ánh xạ chữ cái (`'0'`, `'1'`, ...), trả về danh sách rỗng `[]`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng một bảng ánh xạ tĩnh `keypad` kiểu `std::vector<std::string>` độ dài 10 để tra cứu nhanh tập ký tự tương ứng với từng chữ số trong $O(1)$.
- Sử dụng **Quay lui (Backtracking)** duyệt theo chiều sâu:
  - Ở độ sâu `index` (tương ứng phím thứ `index` trong `digits`), duyệt từng chữ cái thuộc phím đó, nối vào chuỗi tạm `current`, gọi đệ quy cho `index + 1`, rồi `pop_back()` để thử chữ cái tiếp theo.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra đầu vào: nếu `digits` rỗng, trả về danh sách rỗng ngay.
2. **Bước 2:** Khởi tạo bảng ánh xạ `keypad` cho các phím `0..9` và kiểm tra mọi ký tự trong `digits` phải thuộc `'2'..'9'` (nếu không hợp lệ, trả về danh sách rỗng).
3. **Bước 3:** Khởi tạo chuỗi tạm `current` (đặt `reserve(digits.size())`) và mảng kết quả `results`.
4. **Bước 4:** Gọi hàm đệ quy `backtrackKeypad(digits, 0, keypad, current, results)`:
   - Điều kiện dừng: khi `index == digits.size()`, thêm `current` vào `results` và quay lại.
   - Với phím hiện tại `digit = digits[index] - '0'`, lần lượt thử từng ký tự trong `keypad[digit]`: thêm vào `current`, đệ quy `index + 1`, sau đó xóa ký tự cuối khỏi `current`.
5. **Bước 5:** Trả về `results`.

## 4. Phân tích độ phức tạp
Với $n$ là độ dài chuỗi `digits` (tối đa mỗi phím có 4 chữ cái, như phím `7` và `9`):
- **Độ phức tạp thời gian:** $O(n \cdot 4^n)$ trong trường hợp xấu nhất, do có tối đa $4^n$ tổ hợp được sinh ra và mỗi tổ hợp tốn $O(n)$ để sao chép vào kết quả.
- **Độ phức tạp không gian:** $O(n)$ cho ngăn xếp đệ quy và chuỗi tạm `current` (không tính bộ nhớ lưu đầu ra $O(n \cdot 4^n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (2 phím) | `"23"` | `["AD", "AE", "AF", "BD", "BE", "BF", "CD", "CE", "CF"]` |
| 2 | Trường hợp biên (chuỗi rỗng) | `""` | `[]` |
| 3 | Phím đơn có 4 chữ cái | `"7"` | `["P", "Q", "R", "S"]` |
| 4 | Phím số lặp lại | `"22"` | `["AA", "AB", "AC", "BA", "BB", "BC", "CA", "CB", "CC"]` |
| 5 | Chứa phím không có chữ cái (`0`) | `"203"` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

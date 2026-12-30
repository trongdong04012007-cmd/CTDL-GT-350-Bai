# Bài 271: Combinations of words formed by replacing given numbers with corresponding alphabets (Tổ hợp các từ tạo thành bằng cách thay thế các số cho trước bằng chữ cái tương ứng)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_271_combinations_of_words_formed_by_replacing_given_numbers_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng các chữ số nguyên (`0` đến `9`), hãy tìm tất cả các chuỗi chữ cái in hoa có thể tạo thành bằng cách thay thế liên tiếp 1 hoặc 2 chữ số cạnh nhau bởi ký tự tương ứng trong bảng chữ cái tiếng Anh (`1 -> A`, `2 -> B`, ..., `26 -> Z`).
- **Đầu vào (Input):** Mảng số nguyên `digits` gồm $N$ chữ số.
- **Đầu ra (Output):** Danh sách tất cả các chuỗi từ hợp lệ có thể tạo thành khi duyệt hết mảng `digits`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Tại mỗi vị trí `index` trong mảng `digits`, ta có tối đa 2 lựa chọn tạo nhánh tiếp theo:
1. **Nhánh trái:** Lấy 1 chữ số `digits[index]` (nếu nằm trong đoạn `[1, 9]`) để ánh xạ sang `'A' .. 'I'`.
2. **Nhánh phải:** Ghép 2 chữ số `digits[index]` và `digits[index + 1]` thành số `twoDigits` (nếu nằm trong đoạn `[10, 26]`) để ánh xạ sang `'J' .. 'Z'`.

Quá trình phân nhánh này tự nhiên hình thành một **Cây nhị phân quyết định (Binary Tree)** với mỗi nút lưu chuỗi ký tự tích lũy từ gốc đến nút đó. Tất cả các từ hợp lệ hoàn chỉnh chính là các nút lá đạt được khi `index == N`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra điều kiện biên; nếu mảng `digits` rỗng thì trả về danh sách kết quả rỗng.
- **Bước 2:** Khởi tạo nút gốc `root` của cây nhị phân với chuỗi rỗng `""` và bắt đầu đệ quy tại `index = 0`.
- **Bước 3:** Tại mỗi nút ở vị trí `index`:
  - Nếu `index == N`, thêm chuỗi tại nút hiện tại vào danh sách kết quả (nếu khác rỗng) rồi quay lui.
  - Nếu `digits[index]` nằm trong `[1, 9]`, tạo nút con trái `node->left` nối thêm ký tự tương ứng và gọi đệ quy cho `index + 1`.
  - Nếu còn ít nhất 2 phần tử và số ghép `digits[index] * 10 + digits[index + 1]` nằm trong `[10, 26]`, tạo nút con phải `node->right` nối thêm ký tự tương ứng và gọi đệ quy cho `index + 2`.
- **Bước 4:** Giải phóng bộ nhớ toàn bộ cây nhị phân sau khi thu thập xong kết quả và trả về danh sách từ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(2^N)$ trong trường hợp xấu nhất (khi mọi cặp chữ số liên tiếp đều tạo thành số hợp lệ trong `[10, 26]`, số lượng nút trên cây và số từ sinh ra tối đa cỡ số Fibonacci $F_{N+1} \le 2^N$).
- **Độ phức tạp không gian:** $O(N \cdot F_{N+1})$ cho việc lưu trữ cây nhị phân quyết định và danh sách kết quả; chiều sâu ngăn xếp đệ quy là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản 3 chữ số | `[1, 2, 2]` | `["ABB", "AV", "LB"]` |
| 2 | Mảng 4 chữ số có nhiều cách ghép | `[1, 2, 2, 1]` | `["ABBA", "ABU", "AVA", "LBA", "LU"]` |
| 3 | Chứa số `0` (chỉ ghép được `10->J`) và `27 > 26` | `[1, 0, 2, 7]` | `["JBG"]` |
| 4 | Trường hợp biên mảng rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

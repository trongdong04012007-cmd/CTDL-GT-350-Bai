# Bài 099: Find all Lexicographic Permutations of a String (Tìm tất cả hoán vị theo thứ tự từ điển của chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_099_find_all_lexicographic_permutations_of_a_string_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $N$. Hãy tìm và liệt kê tất cả các hoán vị phân biệt của chuỗi `s` theo thứ tự từ điển tăng dần.
- **Input:** Chuỗi `s` (có thể chưa được sắp xếp và có thể chứa ký tự trùng lặp).
- **Output:** Danh sách các chuỗi hoán vị phân biệt sắp xếp tăng dần theo thứ tự từ điển (trả về danh sách rỗng nếu `s` rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sắp xếp chuỗi `s` tăng dần để thu được hoán vị nhỏ nhất, sau đó liên tục sinh **hoán vị kế tiếp theo thứ tự từ điển** bằng thuật toán lặp (không dùng đệ quy):
- Tại mỗi bước, tìm cặp phần tử tăng dần gần cuối nhất (`s[i] < s[i + 1]`). Nếu không có, tức chuỗi đã giảm dần hoàn toàn và ta đã ở hoán vị cuối cùng.
- Vì thuật toán luôn tìm `s[i] < s[i + 1]` và `s[j] > s[i]` (so sánh chặt), các hoán vị trùng lặp khi có ký tự giống nhau sẽ tự động bị bỏ qua mà không cần `std::set` hay mảng đánh dấu.
- **Cấu trúc dữ liệu:** `std::string` biến đổi tại chỗ và `std::vector<std::string>` lưu kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi `s` rỗng, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp chuỗi `s` theo thứ tự tăng dần (`std::sort`).
3. **Bước 3:** Thêm `s` hiện tại vào `result`, sau đó lặp hàm `nextLexPermutation(s)`:
   - Tìm chỉ số `i` lớn nhất sao cho `s[i] < s[i + 1]`. Nếu `i < 0`, dừng lại (trả về `false`).
   - Tìm chỉ số `j` lớn nhất bên phải `i` sao cho `s[j] > s[i]`.
   - Hoán đổi `s[i]` và `s[j]`.
   - Đảo ngược đoạn `s[i + 1 .. N - 1]` để phần đuôi trở thành nhỏ nhất theo thứ tự từ điển.
   - Trả về `true` và tiếp tục thêm `s` vào `result`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot P)$, trong đó $P \le N!$ là số lượng hoán vị phân biệt của chuỗi `s`. Bước sắp xếp ban đầu tốn $O(N \log N)$, mỗi bước sinh hoán vị kế tiếp tốn trung bình $O(1)$ và tối đa $O(N)$, cộng thêm $O(N)$ sao chép chuỗi vào danh sách kết quả.
- **Độ phức tạp không gian:** $O(N \cdot P)$ để lưu toàn bộ kết quả đầu ra; không gian phụ trợ của thuật toán sinh là $O(1)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi ký tự phân biệt chưa sắp xếp | `"BCA"` | `[ABC, ACB, BAC, BCA, CAB, CBA]` |
| 2 | Chuỗi có ký tự trùng lặp | `"BAA"` | `[AAB, ABA, BAA]` |
| 3 | Chuỗi 1 ký tự và chuỗi rỗng | `"A"`, `""` | `[A], (empty)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 105: Reverse given string using Recursion (Đảo ngược chuỗi bằng đệ quy)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_105_reverse_given_string_using_recursion_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy đảo ngược thứ tự các ký tự trong chuỗi bằng kỹ thuật **đệ quy (Recursion)**.
- **Input:** Chuỗi ký tự `s` có độ dài $n \ge 0$.
- **Output:** Chuỗi `s` sau khi đã đảo ngược.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một chuỗi độ dài $n$ được đảo ngược bằng cách hoán đổi ký tự đầu tiên và ký tự cuối cùng, sau đó giải quyết bài toán con tương tự cho phần chuỗi con ở giữa có độ dài $n - 2$:
- **Trường hợp cơ sở (Base case):** Chuỗi rỗng hoặc chỉ còn tối đa 1 ký tự (`left >= right`) thì không cần hoán đổi nữa.
- **Bước đệ quy (Recursive step):** Hoán đổi `s[left]` và `s[right]`, rồi gọi đệ quy cho đoạn `[left + 1, right - 1]`.
- Ngoài hàm đệ quy tại chỗ, chương trình cũng cài đặt hàm đệ quy trả về chuỗi mới từ cuối về đầu để minh họa thêm góc nhìn hàm thuần túy.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Gọi hàm đệ quy `reverseRecursiveHelper(s, 0, n - 1)` (nếu chuỗi không rỗng).
2. **Bước 2 (Base case):** Kiểm tra nếu `left >= right`, kết thúc lời gọi và trả về ngay (`return`).
3. **Bước 3 (Xử lý tại tầng hiện tại):** Hoán đổi hai ký tự `s[left]` và `s[right]`.
4. **Bước 4 (Gọi đệ quy):** Gọi `reverseRecursiveHelper(s, left + 1, right - 1)` để xử lý phần chuỗi con còn lại cho tới khi hoàn tất.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, vì hàm đệ quy thực hiện khoảng $n / 2$ lần gọi, mỗi lần tốn thời gian $O(1)$.
- **Độ phức tạp không gian:** $O(n)$ cho ngăn xếp lời gọi đệ quy (call stack có độ sâu $\lfloor n / 2 \rfloor$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: chuỗi thường và ký tự đặc biệt | `"algorithm"`, `"C++11"` | `"mhtirogla"`, `"11++C"` |
| 2 | Biên: chuỗi rỗng và chuỗi 1 ký tự | `""`, `"X"` | `""`, `"X"` |
| 3 | Đặc biệt: palindrome, ký tự lặp và khoảng trắng | `"madam"`, `"aabbcc"`, `"Data Structures"` | `"madam"`, `"ccbbaa"`, `"serutcurtS ataD"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

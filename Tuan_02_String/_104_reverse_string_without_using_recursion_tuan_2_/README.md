# Bài 104: Reverse String without using Recursion (Đảo ngược chuỗi không dùng đệ quy)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_104_reverse_string_without_using_recursion_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy đảo ngược thứ tự các ký tự trong chuỗi mà **không sử dụng đệ quy**.
- **Input:** Chuỗi ký tự `s` có độ dài $n \ge 0$.
- **Output:** Chuỗi `s` sau khi đã được đảo ngược từ cuối lên đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để đảo ngược chuỗi không dùng đệ quy, phương pháp tối ưu nhất là kỹ thuật **Hai con trỏ (Two Pointers)** trực tiếp tại chỗ:
- Đặt một con trỏ `left` ở đầu chuỗi (`0`) và con trỏ `right` ở cuối chuỗi (`n - 1`).
- Lần lượt hoán đổi hai ký tự ở hai đầu rồi tiến dần vào giữa cho tới khi `left >= right`.
- Ngoài ra, chương trình cũng minh họa cách dùng cấu trúc **Ngăn xếp (`std::stack<char>`)** dựa trên tính chất LIFO (Last-In First-Out) như một phương án lặp khác.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `left = 0` và `right = static_cast<int>(s.size()) - 1`.
2. **Bước 2:** Kiểm tra điều kiện lặp `while (left < right)`.
3. **Bước 3:** Trong mỗi bước lặp, hoán đổi giá trị `s[left]` và `s[right]`.
4. **Bước 4:** Tăng `left` thêm `1` (`++left`) và giảm `right` đi `1` (`--right`).
5. **Bước 5:** Khi vòng lặp kết thúc (`left >= right`), toàn bộ chuỗi `s` đã được đảo ngược hoàn chỉnh.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, trong đó $n$ là độ dài chuỗi (vòng lặp thực hiện đúng $\lfloor n / 2 \rfloor$ phép hoán đổi).
- **Độ phức tạp không gian:** $O(1)$ cho phương pháp hai con trỏ tại chỗ (không cấp phát bộ nhớ phụ). Phương pháp dùng `std::stack` tốn $O(n)$ bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: chuỗi độ dài lẻ và chẵn | `"Hello, World!"`, `"abcd"` | `"!dlroW ,olleH"`, `"dcba"` |
| 2 | Biên: chuỗi rỗng và chuỗi 1 ký tự | `""`, `"A"` | `""`, `"A"` |
| 3 | Đặc biệt: chuỗi đối xứng (palindrome) và chuỗi chứa khoảng trắng/số | `"racecar"`, `"123 456 789"` | `"racecar"`, `"987 654 321"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

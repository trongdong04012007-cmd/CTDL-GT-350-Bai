# Bài 106: Reverse a String in Java in 10 different ways (Đảo ngược chuỗi theo 10 cách khác nhau)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_106_reverse_a_string_in_java_in_10_different_ways_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy cài đặt **10 phương pháp khác nhau** để đảo ngược chuỗi đó (tương ứng với 10 kỹ thuật phổ biến trong bài gốc Java như `StringBuilder`, `char[]`, `Stack`, đệ quy, XOR swap, `Collections.reverse`, v.v., được chuyển thể hoàn chỉnh sang C++11 chuẩn).
- **Input:** Chuỗi ký tự `s`.
- **Output:** Chuỗi đảo ngược của `s` và kiểm chứng cả 10 cách đều trả về cùng một kết quả chính xác.

## 2. Ý tưởng & Cấu trúc dữ liệu
Mỗi phương pháp tiếp cận khai thác một cấu trúc dữ liệu hoặc tính năng thư viện chuẩn khác nhau của C++11:
1. **Hai con trỏ (`std::swap`):** Hoán đổi đối xứng tại chỗ.
2. **`std::reverse`:** Hàm chuẩn trong `<algorithm>`.
3. **Reverse Iterators (`rbegin()` / `rend()`):** Khởi tạo chuỗi trực tiếp từ bộ lặp ngược.
4. **Vòng lặp ngược (Backward loop):** Duyệt chỉ số từ `n - 1` về `0` và nối vào kết quả.
5. **Ngăn xếp (`std::stack<char>`):** Đẩy lần lượt rồi lấy ra theo thứ tự LIFO.
6. **Đệ quy (Recursion):** Hoán đổi hai đầu và thu hẹp đoạn `[left + 1, right - 1]`.
7. **XOR Swap:** Hoán đổi hai ký tự không cần biến tạm nhờ tính chất `a ^ b ^ b = a` (luôn bảo vệ `left < right`).
8. **Mảng ký tự (`std::vector<char>`):** Tương đương `toCharArray()` + `Collections.reverse()`.
9. **Hàng đợi hai đầu (`std::deque<char>`):** Dùng `push_front` đưa từng ký tự lên đầu.
10. **Luồng chuỗi (`std::ostringstream`):** Tương đương `StringBuilder` ghi ngược các ký tự.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Xây dựng 10 hàm độc lập tương ứng với 10 cách tiếp cận nêu trên.
2. **Bước 2:** Đảm bảo các hàm đều xử lý an toàn trường hợp biên như chuỗi rỗng `""` hoặc chuỗi có 1 ký tự (không truy cập ngoài phạm vi mảng, không XOR khi `left == right`).
3. **Bước 3:** Viết hàm kiểm chứng `verifyAll10Ways(input, expected)` gọi lần lượt cả 10 hàm trên cùng một `input` và dùng `assert` xác nhận tất cả đều khớp `expected`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** Tất cả 10 phương pháp đều chạy trong thời gian tuyến tính $O(n)$ với $n$ là độ dài chuỗi.
- **Độ phức tạp không gian:**
  - Nếu tính theo biến đổi in-place (như Cách 1, 2, 7 khi không cần tạo bản sao): $O(1)$ bộ nhớ phụ.
  - Các cách tạo chuỗi/bộ đệm trung gian (Cách 3, 4, 5, 8, 9, 10) và đệ quy (Cách 6 - call stack): $O(n)$ bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: chuỗi có chữ, khoảng trắng và ký hiệu | `"Antigravity C++"` | `"++C ytivargitnA"` |
| 2 | Biên: chuỗi rỗng, 1 ký tự, 2 ký tự | `""`, `"Z"`, `"ab"` | `""`, `"Z"`, `"ba"` |
| 3 | Đặc biệt: palindrome, khoảng trắng đầu/cuối và ký tự lặp | `"level"`, `"  aabb  "` | `"level"`, `"  bbaa  "` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 333: Find first k non-repeating characters in a string in single traversal (Tìm k ký tự không lặp lại đầu tiên trong chuỗi chỉ với một lần duyệt)

- **Tuần:** Tuần 11 — Heap (Heap, String)
- **Thư mục:** `_333_find_first_k_non_repeating_characters_in_a_string_in_si_tuan_11_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` và một số nguyên $k$. Yêu cầu tìm $k$ ký tự không lặp lại đầu tiên (xuất hiện đúng 1 lần trong `s`, theo đúng thứ tự xuất hiện từ trái sang phải) mà **chỉ được duyệt qua chuỗi `s` đúng một lần duy nhất**. Nếu tổng số ký tự không lặp lại ít hơn $k$, trả về toàn bộ các ký tự đó.

- **Input:** Chuỗi `s` độ dài $n$ và số nguyên $k$.
- **Output:** Danh sách tối đa $k$ ký tự không lặp lại đầu tiên trong `s`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để không phải duyệt lại chuỗi `s` lần thứ hai:
- Ta sử dụng 2 mảng kích thước cố định `256` (theo bảng mã ASCII mở rộng): `count[256]` để đếm số lần xuất hiện và `firstIndex[256]` để ghi nhận chỉ số xuất hiện đầu tiên của mỗi ký tự trong lần duyệt duy nhất qua `s`.
- Sau khi duyệt xong chuỗi `s`, thay vì duyệt lại `s`, ta chỉ duyệt qua bảng ký tự cố định `0..255` và đưa các cặp `(firstIndex[c], c)` có `count[c] == 1` vào một **Min-Heap** (`std::priority_queue` với `std::greater`).
- Cuối cùng rút tối đa $k$ phần tử từ đỉnh Min-Heap sẽ thu được các ký tự không lặp lại theo đúng thứ tự chỉ số nhỏ nhất (từ trái sang phải).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu $k \le 0$ hoặc chuỗi `s` rỗng, trả về danh sách rỗng. Khởi tạo hai mảng `count[256]` và `firstIndex[256]` bằng `0`.
2. **Bước 2 (Duyệt duy nhất chuỗi):** Duyệt `i` từ $0$ đến $n - 1$:
   - Ép kiểu `unsigned char ch = s[i]`.
   - Nếu `count[ch] == 0`, gán `firstIndex[ch] = i`.
   - Tăng `count[ch]` lên 1.
3. **Bước 3 (Nạp Min-Heap):** Duyệt `c` từ $0$ đến $255$; nếu `count[c] == 1`, đẩy cặp `(firstIndex[c], (char)c)` vào Min-Heap.
4. **Bước 4 (Trích xuất kết quả):** Lấy ra tối đa $k$ phần tử từ đỉnh Min-Heap (khi Heap chưa rỗng) và thêm ký tự tương ứng vào kết quả trả về.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n + |\Sigma| \log |\Sigma|) = O(n)$ với $n$ là độ dài chuỗi và $|\Sigma| = 256$ là kích thước bảng chữ cái hằng số. Chuỗi `s` chỉ được duyệt đúng 1 lần ($O(n)$), thao tác trên bảng $256$ ký tự và Min-Heap là hằng số.
- **Độ phức tạp không gian:** $O(|\Sigma|) = O(1)$ bộ nhớ phụ (chỉ dùng hai mảng kích thước $256$ và Min-Heap chứa tối đa $256$ phần tử).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi kinh điển có lặp xen kẽ | `s = "ABCDBAGHCHFAC"`, `k = 3` | `['D', 'G', 'F']` |
| 2 | Chuỗi toàn ký tự lặp (và kiểm tra chuỗi rỗng) | `s = "aabbcc"`, `k = 2` | `[]` |
| 3 | `k` lớn hơn số ký tự duy nhất (và chuỗi toàn phân biệt) | `s = "abacbd"`, `k = 5` | `['c', 'd']` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

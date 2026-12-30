# Bài 242: Find all lexicographically next permutations of a string sorted in ascending order (Tìm tất cả hoán vị kế tiếp theo thứ tự từ điển của chuỗi)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_242_find_all_lexicographically_next_permutations_of_a_strin_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy sắp xếp chuỗi theo thứ tự tăng dần rồi liệt kê tất cả các hoán vị phân biệt của chuỗi theo thứ tự từ điển tăng dần bằng cách liên tiếp tìm hoán vị kế tiếp.

**Yêu cầu:**
- **Input:** Chuỗi ký tự `s` có độ dài $N$.
- **Output:** Danh sách toàn bộ các hoán vị phân biệt của `s` theo thứ tự từ điển tăng dần (trả về danh sách rỗng nếu chuỗi đầu vào rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Sắp xếp khởi đầu:** Sắp xếp chuỗi `s` tăng dần (`std::sort`) để thu được hoán vị nhỏ nhất theo thứ tự từ điển.
- **Thuật toán sinh hoán vị kế tiếp (Narayana Pandita / `next_permutation`):**
  - Tiền tố không đổi càng dài càng tốt để độ tăng từ điển là nhỏ nhất có thể.
  - Từ phải sang trái, tìm điểm gãy đầu tiên `i` có `s[i] < s[i + 1]`. Đoạn hậu tố `s[i + 1 .. n - 1]` chắc chắn đang giảm dần.
  - Đổi chỗ `s[i]` với phần tử nhỏ nhất ở hậu tố mà lớn hơn `s[i]` (tức vị trí `j` ngoài cùng bên phải thỏa `s[j] > s[i]`), sau đó đảo ngược hậu tố để nó trở thành nhỏ nhất (tăng dần).
- Cơ chế so sánh chặt (`>=` và `<=`) giúp thuật toán **tự động bỏ qua các hoán vị trùng lặp** khi chuỗi có ký tự giống nhau.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên & sắp xếp):** Nếu `s` rỗng, trả về danh sách rỗng. Ngược lại, sắp xếp `s` tăng dần bằng `std::sort`.
2. **Bước 2 (Ghi nhận hoán vị hiện tại):** Thêm `s` vào danh sách kết quả.
3. **Bước 3 (Tìm điểm gãy `i`):** Duyệt `i` từ `n - 2` về `0` đến khi gặp `s[i] < s[i + 1]`. Nếu `i < 0` tức là chuỗi đã giảm dần hoàn toàn (hoán vị lớn nhất), dừng vòng lặp.
4. **Bước 4 (Hoán đổi & đảo hậu tố):** Tìm `j` lớn nhất sao cho `s[j] > s[i]`, hoán đổi `s[i]` và `s[j]`, rồi đảo ngược đoạn `s[i + 1 .. n - 1]`. Quay lại Bước 2.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log N + P \cdot N)$, với $P \le N!$ là số hoán vị phân biệt của chuỗi `s`. Mỗi bước sinh hoán vị kế tiếp tốn tối đa $O(N)$ (trung bình $O(1)$).
- **Độ phức tạp không gian:** $O(N)$ cho thao tác tại chỗ trên chuỗi (không tính $O(P \cdot N)$ của danh sách kết quả).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi chưa sắp xếp có các ký tự phân biệt | `"CBA"` | `["ABC", "ACB", "BAC", "BCA", "CAB", "CBA"]` |
| 2 | Chuỗi có ký tự trùng lặp | `"ABA"` | `["AAB", "ABA", "BAA"]` |
| 3 | Trường hợp biên 1 ký tự và chuỗi rỗng | `"X"`, `""` | `["X"]`, `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

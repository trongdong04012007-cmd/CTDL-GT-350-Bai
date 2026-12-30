# Bài 088: Iterative Approach to find Permutations of a String in C++ and Java (Phương pháp lặp tìm tất cả hoán vị của chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_088_iterative_approach_to_find_permutations_of_a_string_in_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11 — cài đặt phiên bản C++11 chuẩn thay vì Java để đồng bộ với hệ thống bài tập)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy tìm tất cả các hoán vị phân biệt của chuỗi `s` bằng **phương pháp lặp (iterative)** (không dùng đệ quy / quay lui). Nếu chuỗi rỗng, trả về danh sách rỗng.

- **Đầu vào (Input):** Chuỗi ký tự `s`.
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa toàn bộ các hoán vị phân biệt của `s` theo thứ tự từ điển tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Thay vì đệ quy có nguy cơ tràn ngăn xếp và dễ sinh trùng khi chuỗi có ký tự giống nhau, ta cài đặt tường minh thuật toán lặp **sinh hoán vị kế tiếp theo thứ tự từ điển (Narayana Pandita / Next Lexicographical Permutation)**:
  1. Sắp xếp chuỗi `s` tăng dần để có hoán vị nhỏ nhất.
  2. Lặp lại thao tác biến đổi `s` sang hoán vị lớn hơn nhỏ nhất kế tiếp cho đến khi toàn bộ chuỗi giảm dần (không còn hoán vị kế tiếp).
  - Cách làm này hoàn toàn dùng vòng lặp, vừa tránh đệ quy vừa tự động xử lý chính xác trường hợp có ký tự trùng lặp mà không cần `std::set`.
- **Cấu trúc dữ liệu:** `std::string` để thao tác tại chỗ trên hoán vị hiện tại và `std::vector<std::string>` để lưu danh sách kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu chuỗi `s` rỗng, trả về danh sách rỗng.
2. **Bước 2:** Sắp xếp các ký tự của `s` theo thứ tự tăng dần (`std::sort`).
3. **Bước 3:** Dùng vòng lặp `do ... while`:
   - Thêm `s` hiện tại vào danh sách `result`.
   - Gọi hàm lặp `nextLexicographicalPermutation(s)`:
     - Tìm chỉ số `i` lớn nhất sao cho `s[i] < s[i + 1]`. Nếu không tồn tại (`i < 0`), kết thúc thuật toán.
     - Tìm chỉ số `j > i` lớn nhất sao cho `s[j] > s[i]`.
     - Hoán đổi `s[i]` và `s[j]`, rồi đảo ngược đoạn hậu tố `s[i + 1 .. n - 1]`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \cdot n!)$ trong trường hợp tất cả $n$ ký tự đều phân biệt (có $n!$ hoán vị, mỗi lần chuyển sang hoán vị kế tiếp và sao chép chuỗi tốn $O(n)$).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ cho quá trình sinh hoán vị tại chỗ (và $O(n \cdot n!)$ để lưu danh sách kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản các ký tự phân biệt | `"ABC"` | `["ABC", "ACB", "BAC", "BCA", "CAB", "CBA"]` |
| 2 | Trường hợp biên: chuỗi rỗng và 1 ký tự | `""` và `"Z"` | `[]` và `["Z"]` |
| 3 | Chuỗi có ký tự trùng lặp (không sinh trùng) | `"BAA"` | `["AAB", "ABA", "BAA"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

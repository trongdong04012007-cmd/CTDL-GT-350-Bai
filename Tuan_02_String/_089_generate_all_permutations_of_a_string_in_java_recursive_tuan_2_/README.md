# Bài 089: Generate all Permutations of a String in Java | Recursive & Iterative (Sinh tất cả hoán vị của một chuỗi bằng Đệ quy và Lặp)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_089_generate_all_permutations_of_a_string_in_java_recursive_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

> **Lưu ý:** Tên bài gốc tham khảo phiên bản triển khai trên Java (`in Java`), trong repo này bài tập được cài đặt đầy đủ bằng **C++11 chuẩn** tương đương với hai cách tiếp cận: Đệ quy (Recursive) và Lặp (Iterative).

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s` có độ dài $n$. Hãy sinh ra tất cả các hoán vị phân biệt (distinct permutations) của các ký tự trong chuỗi `s` theo thứ tự từ điển.
- **Đầu vào (Input):** Chuỗi ký tự `s` (có thể rỗng, có 1 ký tự, hoặc chứa ký tự trùng lặp).
- **Đầu ra (Output):** Danh sách `std::vector<std::string>` chứa tất cả các hoán vị của `s` theo thứ tự từ điển (nếu `s` rỗng, trả về danh sách rỗng `[]`).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta cài đặt cả hai phương pháp kinh điển để đối chiếu kết quả:
1. **Phương pháp Đệ quy (Quay lui - Backtracking):**
   - Sắp xếp chuỗi `s` tăng dần để đảm bảo thứ tự từ điển và gom các ký tự giống nhau nằm cạnh nhau.
   - Dùng mảng đánh dấu `used` kiểu `std::vector<bool>` (kích thước $n$) và chuỗi tạm `current` để xây dựng từng vị trí.
   - Để tránh sinh hoán vị trùng khi chuỗi có ký tự lặp, nếu `sortedStr[i] == sortedStr[i - 1]` và `sortedStr[i - 1]` chưa được dùng (`!used[i - 1]`), ta bỏ qua nhánh `i`.
2. **Phương pháp Lặp (Iterative — Thuật toán Narayana Pandita / Next Permutation):**
   - Bắt đầu từ hoán vị nhỏ nhất theo thứ tự từ điển (chuỗi đã sắp xếp tăng dần).
   - Ở mỗi vòng lặp, biến đổi trực tiếp chuỗi hiện tại thành hoán vị lớn hơn kế tiếp theo thứ tự từ điển cho đến khi đạt hoán vị lớn nhất (giảm dần toàn bộ).

## 3. Các bước thực hiện giải thuật
### Cách 1: Đệ quy (Backtracking)
1. **Bước 1:** Nếu `s` rỗng, trả về danh sách rỗng. Ngược lại, sắp xếp `s` tăng dần.
2. **Bước 2:** Gọi hàm đệ quy với chuỗi hiện tại `current = ""` và mảng `used` toàn `false`.
3. **Bước 3:** Nếu `current.size() == s.size()`, thêm `current` vào kết quả và quay lui.
4. **Bước 4:** Duyệt chỉ số `i` từ `0` đến `n - 1`: bỏ qua nếu `used[i] == true` hoặc gặp ký tự trùng chưa được dùng trước đó (`i > 0 && s[i] == s[i - 1] && !used[i - 1]`).
5. **Bước 5:** Đánh dấu `used[i] = true`, thêm `s[i]` vào `current`, gọi đệ quy cho bước tiếp theo, rồi hoàn tác (`pop_back`, `used[i] = false`).

### Cách 2: Lặp (Next Lexicographical Permutation)
1. **Bước 1:** Nếu `s` rỗng, trả về danh sách rỗng. Sắp xếp `s` tăng dần và đưa vào danh sách kết quả.
2. **Bước 2:** Tìm chỉ số `i` lớn nhất sao cho `s[i] < s[i + 1]`. Nếu không tồn tại (`i < 0`), đã duyệt hết mọi hoán vị, dừng thuật toán.
3. **Bước 3:** Tìm chỉ số `j > i` lớn nhất sao cho `s[j] > s[i]`.
4. **Bước 4:** Hoán đổi `s[i]` và `s[j]`, sau đó đảo ngược đoạn hậu tố `[i + 1, n - 1]`.
5. **Bước 5:** Đưa chuỗi mới vào kết quả và lặp lại Bước 2.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \cdot n!)$ trong trường hợp xấu nhất (tất cả $n$ ký tự phân biệt). Có tối đa $n!$ hoán vị và mỗi hoán vị mất $O(n)$ để sao chép vào kết quả (và trung bình $O(1)$ hoặc tối đa $O(n)$ để chuyển sang hoán vị kế tiếp).
- **Độ phức tạp không gian:**
  - *Lưu trữ kết quả:* $O(n \cdot n!)$ để chứa tối đa $n!$ chuỗi độ dài $n$.
  - *Không gian phụ trợ:* Cách đệ quy tốn $O(n)$ cho ngăn xếp lời gọi hàm và mảng `used`; cách lặp chỉ tốn $O(1)$ không gian phụ trợ (ngoài bản sao chuỗi đầu vào).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi cơ bản gồm các ký tự phân biệt | `"ABC"` | `["ABC", "ACB", "BAC", "BCA", "CAB", "CBA"]` |
| 2 | Trường hợp biên: chuỗi rỗng | `""` | `[]` |
| 3 | Trường hợp biên: chuỗi 1 ký tự | `"A"` | `["A"]` |
| 4 | Trường hợp đặc biệt: chuỗi có ký tự trùng lặp | `"AAB"` | `["AAB", "ABA", "BAA"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

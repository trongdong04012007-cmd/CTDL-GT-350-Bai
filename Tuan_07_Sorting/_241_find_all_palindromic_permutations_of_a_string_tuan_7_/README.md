# Bài 241: Find all palindromic permutations of a string (Tìm tất cả các hoán vị đối xứng của một chuỗi)

- **Tuần:** Tuần 7 — Sorting
- **Thư mục:** `_241_find_all_palindromic_permutations_of_a_string_tuan_7_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy tìm tất cả các hoán vị **phân biệt** của `s` sao cho chuỗi kết quả là một chuỗi đối xứng (palindrome), sắp xếp theo thứ tự từ điển tăng dần.

**Yêu cầu:**
- **Input:** Chuỗi `s` có độ dài $N$.
- **Output:** Danh sách các chuỗi đối xứng phân biệt tạo thành từ hoán vị của `s`. Nếu không thể tạo thành palindrome (hoặc chuỗi rỗng), trả về danh sách rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tính chất đối xứng:** Một chuỗi có thể hoán vị thành palindrome khi và chỉ khi có **tối đa 1 ký tự** xuất hiện với số lần lẻ.
- **Giảm một nửa không gian tìm kiếm:** Thay vì sinh toàn bộ $N!$ hoán vị rồi lọc, ta chỉ cần lấy nửa tần suất của mỗi ký tự để tạo chuỗi nửa đầu `half` (độ dài $\lfloor N/2 \rfloor$), cùng với ký tự ở giữa `mid` (nếu có).
- **Sắp xếp & Sinh hoán vị kế tiếp:** Dùng `std::map<char, int>` để thống kê tần suất theo thứ tự ký tự tăng dần, nhờ đó `half` ban đầu đã được sắp xếp tăng dần. Sau đó dùng `std::next_permutation` để sinh lần lượt các hoán vị phân biệt của `half` và ghép `half + mid + reverse(half)`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên):** Nếu chuỗi `s` rỗng, trả về danh sách rỗng.
2. **Bước 2 (Đếm tần suất):** Lưu số lần xuất hiện của từng ký tự trong `s` vào `std::map<char, int> freq`.
3. **Bước 3 (Kiểm tra điều kiện & dựng nửa đầu):** Duyệt `freq`:
   - Nếu số ký tự có tần suất lẻ vượt quá `1`, trả về danh sách rỗng ngay.
   - Nếu gặp ký tự có tần suất lẻ, lưu vào `mid`.
   - Thêm `freq[c] / 2` lần ký tự `c` vào cuối chuỗi `half`.
4. **Bước 4 (Sinh toàn bộ hoán vị đối xứng):** Trong vòng lặp `do ... while (std::next_permutation(half.begin(), half.end()))`:
   - Đảo ngược `half` thành `revHalf`.
   - Thêm `half + mid + revHalf` vào danh sách kết quả.
5. **Bước 5 (Trả kết quả):** Trả về danh sách kết quả đã tự động sắp theo thứ tự từ điển.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left(N + K \cdot N\right)$, với $K \le \left(\lfloor N/2 \rfloor\right)!$ là số hoán vị phân biệt của nửa đầu `half`. Mỗi hoán vị mất $O(N)$ để đảo nửa chuỗi và ghép kết quả.
- **Độ phức tạp không gian:** $O(N)$ cho bộ nhớ phụ trợ (`freq`, `half`, `revHalf`), không tính bộ nhớ lưu trữ $K$ chuỗi đầu ra.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi độ dài chẵn có nhiều palindrome | `"aabb"` | `["abba", "baab"]` |
| 2 | Chuỗi độ dài lẻ có 1 ký tự tần suất lẻ | `"aabbc"` | `["abcba", "bacab"]` |
| 3 | Chuỗi không thể tạo thành palindrome | `"abc"` | `[]` |
| 4 | Chuỗi 1 ký tự, chuỗi lặp đồng nhất và chuỗi rỗng | `"a"`, `"aaa"`, `""` | `["a"]`, `["aaa"]`, `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài #075: Find all possible palindromic substrings in a string (Tìm tất cả các chuỗi con đối xứng trong một chuỗi)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_075_find_all_possible_palindromic_substrings_in_a_string_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một chuỗi ký tự `s`. Hãy tìm tất cả các **chuỗi con đối xứng (palindromic substrings)** phân biệt (không trùng lặp) xuất hiện trong `s`. Một chuỗi con là dãy ký tự liên tiếp trong `s` đọc xuôi hay ngược đều giống nhau.
- **Input:** Chuỗi ký tự `s`.
- **Output:** Danh sách `std::vector<std::string>` chứa các chuỗi con đối xứng phân biệt (được sắp xếp theo thứ tự từ điển).

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng kỹ thuật **Mở rộng từ tâm (Expand Around Center)**:
- Mọi chuỗi đối xứng đều mở rộng ra từ một tâm. Có $2n - 1$ tâm khả dĩ trong chuỗi độ dài $n$:
  - $n$ tâm cho chuỗi đối xứng **độ dài lẻ**: tại mỗi vị trí `i` (`low = i, high = i`).
  - $n - 1$ tâm cho chuỗi đối xứng **độ dài chẵn**: giữa hai vị trí `i` và `i + 1` (`low = i, high = i + 1`).
- Tại mỗi tâm, mở rộng `low` sang trái và `high` sang phải chừng nào `s[low] == s[high]`. Mỗi bước hợp lệ thu được một chuỗi con đối xứng `s.substr(low, high - low + 1)`.
- Sử dụng `std::set<std::string>` để loại bỏ các chuỗi đối xứng trùng nhau và giữ kết quả theo thứ tự từ điển.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `std::set<std::string> palindromes`.
2. **Bước 2:** Duyệt chỉ số `i` từ `0` đến `n - 1` (với `n = s.size()`):
   - Gọi `expandFromCenter(s, i, i, palindromes)` để tìm các chuỗi đối xứng độ dài lẻ có tâm tại `i`.
   - Gọi `expandFromCenter(s, i, i + 1, palindromes)` để tìm các chuỗi đối xứng độ dài chẵn có tâm giữa `i` và `i + 1`.
3. **Bước 3:** Trong `expandFromCenter(s, low, high, palindromes)`:
   - Lặp khi `low >= 0`, `high < n` và `s[low] == s[high]`:
     - Chèn chuỗi con `s.substr(low, high - low + 1)` vào `palindromes`.
     - Giảm `low` đi 1, tăng `high` lên 1.
4. **Bước 4:** Chuyển toàn bộ phần tử trong `palindromes` sang `std::vector<std::string>` và trả về.

## 4. Phân tích độ phức tạp
Với $n$ là độ dài chuỗi đầu vào `s`:
- **Độ phức tạp thời gian:** $O(n^3)$ trong trường hợp xấu nhất (hoặc $O(n^2 \log n)$ nếu tính chi phí trích chuỗi và chèn vào `std::set`), vì có $2n - 1$ tâm, mỗi tâm mở rộng tối đa $O(n)$ bước, và mỗi lần chèn chuỗi độ dài $O(n)$ vào `std::set` tốn $O(n \log K)$ với $K \le n^2$.
- **Độ phức tạp không gian:** $O(n^2)$ trong trường hợp có tối đa $O(n^2)$ chuỗi con đối xứng phân biệt (ví dụ chuỗi gồm các ký tự khác nhau hoặc đối xứng lồng nhau).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản (có đối xứng chẵn & lẻ) | `"google"` | `["e", "g", "goog", "l", "o", "oo"]` |
| 2 | Trường hợp biên (chuỗi rỗng) | `""` | `[]` |
| 3 | Chuỗi gồm toàn ký tự lặp lại | `"aaa"` | `["a", "aa", "aaa"]` |
| 4 | Nhiều chuỗi đối xứng lồng nhau | `"ababa"` | `["a", "aba", "ababa", "b", "bab"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

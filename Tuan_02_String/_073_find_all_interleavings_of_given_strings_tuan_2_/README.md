# Bài #073: Find all interleavings of given strings (Tìm tất cả các chuỗi đan xen của hai chuỗi cho trước)

- **Tuần:** Tuần 2 — String
- **Thư mục:** `_073_find_all_interleavings_of_given_strings_tuan_2_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai chuỗi ký tự `s1` và `s2`. Một chuỗi `S` được gọi là **chuỗi đan xen (interleaving)** của `s1` và `s2` nếu `S` chứa toàn bộ các ký tự của cả `s1` và `s2`, đồng thời giữ nguyên thứ tự tương đối của các ký tự trong `s1` và trong `s2`. Yêu cầu tìm tất cả các chuỗi đan xen phân biệt (không trùng lặp) có thể tạo thành.
- **Input:** Hai chuỗi `s1` và `s2`.
- **Output:** Danh sách `std::vector<std::string>` chứa các chuỗi đan xen phân biệt (được sắp xếp theo thứ tự từ điển).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng kỹ thuật **Quay lui (Backtracking)** để thử lần lượt mọi cách chọn ký tự tiếp theo từ `s1` hoặc `s2`:
  - Tại mỗi bước, duy trì hai chỉ số `i` (vị trí hiện tại trong `s1`) và `j` (vị trí hiện tại trong `s2`), cùng chuỗi tạm `current`.
  - Nếu `i < s1.size()`, có thể lấy `s1[i]` đưa vào `current` rồi đệ quy với `(i + 1, j)`.
  - Nếu `j < s2.size()`, có thể lấy `s2[j]` đưa vào `current` rồi đệ quy với `(i, j + 1)`.
- Khi hai chuỗi có ký tự giống nhau (ví dụ `"AB"` và `"AC"`), các nhánh chọn khác nhau có thể tạo ra cùng một chuỗi kết quả. Vì vậy, dùng `std::set<std::string>` để tự động **loại bỏ trùng lặp** và sắp xếp kết quả theo thứ tự từ điển.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `std::set<std::string> uniqueResults` và chuỗi đệm `current` (đặt dung lượng trước là `s1.size() + s2.size()`).
2. **Bước 2:** Gọi hàm đệ quy `backtrackInterleave(s1, 0, s2, 0, current, uniqueResults)`.
3. **Bước 3:** Trong hàm đệ quy:
   - Nếu `i == s1.size()` và `j == s2.size()`: thêm `current` vào `uniqueResults` và kết thúc nhánh.
   - Nếu `i < s1.size()`: thêm `s1[i]` vào `current`, gọi đệ quy với `i + 1`, sau đó `pop_back()` để quay lui.
   - Nếu `j < s2.size()`: thêm `s2[j]` vào `current`, gọi đệ quy với `j + 1`, sau đó `pop_back()` để quay lui.
4. **Bước 4:** Chuyển các phần tử từ `uniqueResults` sang `std::vector<std::string>` và trả về.

## 4. Phân tích độ phức tạp
Với $m = |s_1|$ và $n = |s_2|$:
- **Độ phức tạp thời gian:** $O\left(\binom{m+n}{m} \cdot (m + n) \cdot \log K\right)$ trong trường hợp tổng quát (với $K \le \binom{m+n}{m}$ là số chuỗi phân biệt), do số lượng phép đan xen tối đa là $\binom{m+n}{m}$, mỗi chuỗi có độ dài $m + n$ khi chèn vào `std::set`.
- **Độ phức tạp không gian:** $O(K \cdot (m + n))$ để lưu các chuỗi kết quả trong `std::set` và $O(m + n)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chuỗi có các ký tự hoàn toàn khác nhau | `s1 = "AB"`, `s2 = "CD"` | `["ABCD", "ACBD", "ACDB", "CABD", "CADB", "CDAB"]` |
| 2 | Trường hợp biên một chuỗi rỗng | `s1 = ""`, `s2 = "XYZ"` | `["XYZ"]` |
| 3 | Hai chuỗi có ký tự trùng nhau | `s1 = "AB"`, `s2 = "AC"` | `["AABC", "AACB", "ABAC", "ACAB"]` |
| 4 | Hai chuỗi giống hệt nhau (1 ký tự) | `s1 = "A"`, `s2 = "A"` | `["AA"]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

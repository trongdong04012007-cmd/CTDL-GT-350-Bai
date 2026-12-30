# Bài 003: Find a duplicate element in a limited range array (Tìm phần tử trùng lặp trong mảng có miền giá trị giới hạn)

- **Tuần:** Tuần 1 — Array
- **Thư mục:** `_003_find_a_duplicate_element_in_a_limited_range_array_tuan_1_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên kích thước `n` chứa các giá trị nằm trong khoảng từ `1` đến `n - 1`, trong đó có duy nhất một phần tử xuất hiện 2 lần (các phần tử còn lại từ `1` đến `n - 1` xuất hiện đúng 1 lần). Hãy tìm giá trị phần tử bị trùng lặp đó.

- **Input:** Một mảng `nums` có `n` số nguyên thuộc `[1, n - 1]`. (Nếu `n <= 1`, không thể có phần tử trùng lặp, trả về `-1`).
- **Output:** Giá trị số nguyên duy nhất bị lặp lại trong mảng (hoặc `-1` nếu mảng không đủ phần tử).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng một chiều (`std::vector<int>`). Không cần dùng thêm cấu trúc dữ liệu phụ nào khác.
- **Ý tưởng thuật toán (sử dụng phép toán bit XOR):**
  Phép toán XOR (`^`) có các tính chất quan trọng:
  - Giao hoán và kết hợp: `a ^ b = b ^ a`, `(a ^ b) ^ c = a ^ (b ^ c)`.
  - `a ^ a = 0` và `a ^ 0 = a`.
  
  Nếu ta lấy tất cả phần tử trong mảng `nums` (gồm tập `[1..n-1]` cộng thêm 1 bản sao của phần tử trùng lặp `x`) rồi XOR tiếp với dãy số từ `1` đến `n - 1`:
  - Mọi số khác `x` xuất hiện tổng cộng `2` lần nên triệt tiêu thành `0`.
  - Riêng số `x` xuất hiện `3` lần (`x ^ x ^ x = x`), nên kết quả cuối cùng chính là `x`.
  
  Cách này tối ưu hơn công thức tính tổng `sum(nums) - (n-1)*n/2` vì **tránh hoàn toàn nguy cơ tràn số nguyên** khi `n` lớn, đồng thời **không làm biến đổi mảng đầu vào** như kỹ thuật đánh dấu âm trực tiếp trên mảng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên. Nếu kích thước mảng `n <= 1`, trả về `-1`.
2. **Bước 2:** Khởi tạo biến `xorAll = 0`.
3. **Bước 3:** Duyệt qua toàn bộ phần tử `nums[i]` trong mảng (`i` từ `0` đến `n - 1`) và cập nhật `xorAll ^= nums[i]`.
4. **Bước 4:** Duyệt biến `val` từ `1` đến `n - 1` và cập nhật `xorAll ^= val`.
5. **Bước 5:** Trả về `xorAll` là phần tử bị trùng lặp cần tìm.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ — Chỉ duyệt mảng một lượt ($n$ phần tử) và duyệt dãy `1..n-1` một lượt ($n - 1$ bước).
- **Độ phức tạp không gian:** $O(1)$ — Chỉ dùng một biến nguyên `xorAll` làm bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản, trùng lặp ở cuối mảng | `[1, 2, 3, 4, 4]` | `4` |
| 2 | Mảng chưa sắp xếp, phần tử trùng nằm rải rác | `[5, 3, 1, 4, 2, 3]` | `3` |
| 3 | Trường hợp mảng nhỏ nhất có trùng lặp (`n = 2`) | `[1, 1]` | `1` |
| 4 | Trường hợp biên: mảng 1 phần tử | `[1]` | `-1` |
| 5 | Trường hợp biên: mảng rỗng | `[]` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
```bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
```

# Bài 118: Create Spiral Matrix from given array (Tạo ma trận xoắn ốc từ mảng cho trước)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_118_create_spiral_matrix_from_given_array_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng 1 chiều `arr` gồm $M \times N$ số nguyên và hai số nguyên dương `rows` ($M$), `cols` ($N$). Hãy xây dựng một ma trận kích thước $M \times N$ bằng cách điền lần lượt các phần tử của mảng `arr` vào ma trận theo **thứ tự xoắn ốc thuận chiều kim đồng hồ**.

- **Input:** Mảng `arr` có độ dài $M \times N$, số hàng `rows` ($M$), số cột `cols` ($N$).
- **Output:** Ma trận 2 chiều kích thước $M \times N$ đã được điền giá trị theo đường xoắn ốc. Nếu kích thước không hợp lệ (`rows <= 0`, `cols <= 0`, hoặc `arr.size() != rows * cols`), trả về ma trận rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán là quá trình đảo ngược của việc duyệt xoắn ốc: thay vì đọc từ ma trận ra mảng, ta khởi tạo một ma trận `rows x cols` chứa giá trị mặc định `0` và dùng một chỉ số `idx` chạy trên mảng `arr` để ghi dần vào ma trận theo 4 biên thu hẹp dần (`top`, `bottom`, `left`, `right`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra tính hợp lệ: nếu `rows <= 0 || cols <= 0 || arr.size() != rows * cols`, trả về ma trận rỗng.
2. **Bước 2:** Cấp phát `matrix` kích thước `rows x cols`. Khởi tạo `top = 0`, `bottom = rows - 1`, `left = 0`, `right = cols - 1`, `idx = 0`.
3. **Bước 3:** Lặp khi `top <= bottom && left <= right`:
   - Điền hàng `top` từ `left` đến `right` bằng `arr[idx++]`, sau đó tăng `top++`.
   - Điền cột `right` từ `top` đến `bottom` bằng `arr[idx++]`, sau đó giảm `right--`.
   - Nếu `top <= bottom`: điền hàng `bottom` từ `right` về `left` bằng `arr[idx++]`, sau đó giảm `bottom--`.
   - Nếu `left <= right`: điền cột `left` từ `bottom` lên `top` bằng `arr[idx++]`, sau đó tăng `left++`.
4. **Bước 4:** Trả về `matrix`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N)$ — mỗi ô của ma trận được gán giá trị đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ bộ nhớ phụ (không tính ma trận kết quả đầu ra kích thước $M \cdot N$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận chữ nhật $3 \times 4$ | `arr = [1..12], rows = 3, cols = 4` | `[[1, 2, 3, 4], [10, 11, 12, 5], [9, 8, 7, 6]]` |
| 2 | Ma trận vuông $3 \times 3$ có số âm/trùng | `arr = [-5, 0, 2, 2, 7, -1, 3, 4, 9], rows = 3, cols = 3` | `[[-5, 0, 2], [4, 9, 2], [3, -1, 7]]` |
| 3 | Trường hợp biên ($1 \times 1$ và $0 \times 0$) | `arr = [-42], 1x1` và `arr = [], 0x0` | `[[-42]]` và `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

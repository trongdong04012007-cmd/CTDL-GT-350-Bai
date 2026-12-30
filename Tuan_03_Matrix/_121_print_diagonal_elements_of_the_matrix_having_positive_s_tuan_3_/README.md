# Bài 121: Print diagonal elements of the matrix having positive slope (In các đường chéo có hệ số góc dương của ma trận)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_121_print_diagonal_elements_of_the_matrix_having_positive_s_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận kích thước $M \times N$. Hãy liệt kê tất cả các đường chéo có hệ số góc dương (tức là đi theo hướng từ dưới-trái lên trên-phải). Trên mỗi đường chéo, các phần tử được xuất lần lượt theo chiều từ dưới-trái lên trên-phải.

- **Input:** Ma trận 2 chiều `mat` kích thước $M \times N$.
- **Output:** Danh sách $M + N - 1$ đường chéo có hệ số góc dương.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nhận xét hình học trên tọa độ ô `(r, c)`:
- Khi di chuyển từ dưới-trái lên trên-phải, hàng giảm 1 (`r - 1`) và cột tăng 1 (`c + 1`), do đó tổng `r + c` là **hằng số** trên cùng một đường chéo!
- Một ma trận $M \times N$ có tổng cộng $M + N - 1$ đường chéo như vậy, ứng với giá trị tổng $s = r + c$ chạy từ `0` đến `M + N - 2`.
- Với mỗi đường chéo có tổng $s$, điểm xuất phát ở phía dưới-trái nhất là:
  - `(s, 0)` nếu `s < M`
  - `(M - 1, s - (M - 1))` nếu `s >= M`

Cấu trúc dữ liệu: `std::vector<std::vector<int>>` để lưu ma trận đầu vào và danh sách các đường chéo kết quả.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu ma trận rỗng thì trả về danh sách rỗng.
- **Bước 2:** Cho chỉ số đường chéo `s` chạy từ `0` đến `rows + cols - 2`:
  - Xác định điểm bắt đầu: `r = (s < rows) ? s : (rows - 1)` và `c = s - r`.
  - Tạo mảng tạm `diag`.
  - Lặp khi `r >= 0 && c < cols`: thêm `mat[r][c]` vào `diag`, giảm `r` đi 1 và tăng `c` lên 1.
  - Thêm `diag` vào danh sách kết quả.
- **Bước 3:** In ra từng đường chéo.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi phần tử của ma trận thuộc về đúng một đường chéo có hệ số góc dương và được truy xuất đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ trợ tính toán (hoặc $O(M \times N)$ nếu tính cả mảng lưu kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận vuông 5x5 chuẩn | `[[1..5], [2..6], [3..7], [4..8], [5..9]]` | `[1], [2,2], [3,3,3], [4,4,4,4], [5,5,5,5,5], [6,6,6,6], [7,7,7], [8,8], [9]` |
| 2 | Ma trận chữ nhật 2x4 có số âm | `[[-1,2,-3,4], [5,-6,7,8]]` | `[-1], [5,2], [-6,-3], [7,4], [8]` |
| 3 | Trường hợp biên 1x1 | `[[99]]` | `[[99]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

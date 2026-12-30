# Bài 120: Change all elements of row i and column j in a matrix to 0 if cell (i, j) has value 0 (Đặt hàng i và cột j về 0 nếu ô (i, j) có giá trị 0)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_120_change_all_elements_of_row_i_and_column_j_in_a_matrix_t_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$. Nếu một ô $(i, j)$ có giá trị bằng `0` trong ma trận ban đầu, hãy đặt toàn bộ các phần tử trên hàng `i` và cột `j` thành `0`. Việc biến đổi không được làm lan truyền dây chuyền sang các hàng/cột khác chỉ vì chúng vừa bị gán thành `0`.

- **Input:** Ma trận 2 chiều `mat` kích thước $M \times N$.
- **Output:** Ma trận `mat` sau khi đã cập nhật các hàng và cột chứa `0` ban đầu thành `0`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt và gán `0` ngay lập tức, các số `0` mới tạo ra sẽ làm hỏng thông tin gốc. Thay vì cấp phát hai mảng đánh dấu `rowZero[M]` và `colZero[N]` tốn $O(M + N)$ bộ nhớ, ta tận dụng **chính hàng đầu tiên (`mat[0][j]`) và cột đầu tiên (`mat[i][0]`)** làm nơi lưu trạng thái đánh dấu (tối ưu không gian phụ về $O(1)$):
- Ta dùng thêm 2 biến boolean `firstRowHasZero` và `firstColHasZero` để ghi nhớ trạng thái ban đầu của hàng 0 và cột 0 trước khi ghi đè nhãn đánh dấu lên chúng.
- Mọi ô `(i, j)` với `i >= 1, j >= 1` có `mat[i][j] == 0` sẽ đặt `mat[i][0] = 0` và `mat[0][j] = 0`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra ma trận rỗng; nếu rỗng thì thoát.
- **Bước 2:** Duyệt hàng 0 để xác định `firstRowHasZero` và duyệt cột 0 để xác định `firstColHasZero`.
- **Bước 3:** Duyệt các ô bên trong (`1 <= i < rows`, `1 <= j < cols`): nếu `mat[i][j] == 0`, đánh dấu `mat[i][0] = 0` và `mat[0][j] = 0`.
- **Bước 4:** Duyệt lại các ô bên trong (`1 <= i < rows`, `1 <= j < cols`): nếu `mat[i][0] == 0` hoặc `mat[0][j] == 0`, gán `mat[i][j] = 0`.
- **Bước 5:** Nếu `firstRowHasZero == true`, đặt toàn bộ hàng 0 về `0`. Nếu `firstColHasZero == true`, đặt toàn bộ cột 0 về `0`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ do duyệt qua các phần tử của ma trận một số hằng lần.
- **Độ phức tạp không gian:** $O(1)$ vì tái sử dụng hàng đầu và cột đầu của chính ma trận làm bộ nhớ đánh dấu, chỉ tốn hai biến boolean phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 5x5 có số 0 ở cả biên và bên trong | `[[1,1,0,1,1], [1,1,1,1,1], [1,1,1,0,1], [1,1,1,1,1], [0,1,1,1,1]]` | `[[0,0,0,0,0], [0,1,0,0,1], [0,0,0,0,0], [0,1,0,0,1], [0,0,0,0,0]]` |
| 2 | Trường hợp biên 1x1 chứa 0 | `[[0]]` | `[[0]]` |
| 3 | Ma trận có số âm, không có số 0 | `[[-5,2,3], [4,-1,6]]` | `[[-5,2,3], [4,-1,6]]` |
| 4 | Ma trận 3x4 có số 0 ở tâm và số âm | `[[-1,2,3,4], [5,0,7,8], [9,10,-2,12]]` | `[[-1,0,3,4], [0,0,0,0], [9,0,-2,12]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 124: In-place rotate the matrix by 90 degrees in clock-wise direction (Xoay ma trận 90 độ theo chiều kim đồng hồ tại chỗ)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_124_in_place_rotate_the_matrix_by_90_degrees_in_clock_wise_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận vuông kích thước $N \times N$. Hãy xoay ma trận một góc 90 độ theo chiều kim đồng hồ ngay tại chỗ (**in-place**, không sử dụng ma trận phụ).

- **Input:** Ma trận vuông `mat` kích thước $N \times N$.
- **Output:** Ma trận `mat` sau khi đã xoay 90 độ theo chiều kim đồng hồ.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một phép xoay ma trận vuông 90 độ cùng chiều kim đồng hồ biến phần tử ở vị trí `(i, j)` thành vị trí `(j, N - 1 - i)`. Ta có thể tách phép biến đổi này thành 2 bước đơn giản hoàn toàn thực hiện được tại chỗ:
1. **Chuyển vị (Transpose):** Đổi chỗ `mat[i][j]` với `mat[j][i]` (đưa `(i, j)` sang `(j, i)`).
2. **Đảo ngược từng hàng (Reverse rows):** Đảo chiều các phần tử trên mỗi hàng `j` (đưa `(j, i)` sang `(j, N - 1 - i)`).

Cấu trúc dữ liệu: chỉ thao tác trực tiếp trên `std::vector<std::vector<int>>` đầu vào.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Lấy kích thước `n = mat.size()`. Nếu `n <= 1`, ma trận không thay đổi nên kết thúc ngay.
- **Bước 2 (Chuyển vị):** Với `i` từ `0` đến `n - 1` và `j` từ `i + 1` đến `n - 1`, hoán đổi `mat[i][j]` và `mat[j][i]`.
- **Bước 3 (Đảo ngược từng hàng):** Với `i` từ `0` đến `n - 1`, đảo ngược toàn bộ hàng `mat[i]` bằng `std::reverse(mat[i].begin(), mat[i].end())`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N^2)$ vì bước chuyển vị duyệt tam giác trên ($N(N-1)/2$ cặp) và bước đảo hàng duyệt $N$ hàng mỗi hàng $N$ phần tử.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ hoán đổi trực tiếp các phần tử trên ma trận gốc, không cấp phát thêm bộ nhớ tỉ lệ theo $N$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận vuông 4x4 chuẩn | `[[1..4], [5..8], [9..12], [13..16]]` | `[[13,9,5,1], [14,10,6,2], [15,11,7,3], [16,12,8,4]]` |
| 2 | Ma trận 3x3 có số âm và trùng lặp | `[[-1,2,2], [0,5,-3], [4,-3,9]]` | `[[4,0,-1], [-3,5,2], [9,-3,2]]` |
| 3 | Trường hợp biên 1x1 | `[[42]]` | `[[42]]` |
| 4 | Trường hợp biên ma trận rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

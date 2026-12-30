# Bài 129: In-place rotate the matrix by 180 degrees (Xoay ma trận 180 độ tại chỗ)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_129_in_place_rotate_the_matrix_by_180_degrees_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$. Hãy xoay ma trận một góc $180^\circ$ trực tiếp tại chỗ (**in-place**, không cấp phát ma trận phụ).

- **Đầu vào (Input):** Tham chiếu đến ma trận `mat` kích thước $M \times N$.
- **Đầu ra (Output):** Ma trận `mat` đã được xoay $180^\circ$ tại chỗ.

## 2. Ý tưởng & Cấu trúc dữ liệu
Khi xoay ma trận kích thước $M \times N$ một góc $180^\circ$, phần tử tại vị trí `(r, c)` sẽ chuyển đến vị trí đối xứng qua tâm ma trận là `(M - 1 - r, N - 1 - c)` và ngược lại.
- Ta chỉ cần hoán đổi cặp phần tử `mat[r][c]` và `mat[M - 1 - r][N - 1 - c]` cho tất cả các hàng nửa trên (`r < M / 2`).
- Nếu `M` là số lẻ, hàng chính giữa `M / 2` đối xứng với chính nó theo chiều dọc nên ta chỉ cần đảo ngược thứ tự các phần tử trên hàng này (`swap(mat[mid][c], mat[mid][N - 1 - c])` với `c < N / 2`).

Cách làm này đúng cho cả ma trận vuông và ma trận hình chữ nhật, đồng thời mỗi phần tử chỉ bị hoán đổi tối đa một lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu ma trận rỗng, kết thúc ngay.
2. **Bước 2:** Duyệt hàng `r` từ `0` đến `rows / 2 - 1` và cột `c` từ `0` đến `cols - 1`:
   - Hoán đổi `mat[r][c]` với `mat[rows - 1 - r][cols - 1 - c]`.
3. **Bước 3:** Nếu `rows` là số lẻ:
   - Đặt `mid = rows / 2`.
   - Duyệt `c` từ `0` đến `cols / 2 - 1`, hoán đổi `mat[mid][c]` với `mat[mid][cols - 1 - c]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi cặp phần tử đối xứng được hoán đổi đúng một lần (tổng $\lfloor M \times N / 2 \rfloor$ phép hoán đổi).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ vì xoay trực tiếp trên ma trận gốc.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận vuông chẵn 4x4 | `[[1,2,3,4],[5,6,7,8],[9,10,11,12],[13,14,15,16]]` | `[[16,15,14,13],[12,11,10,9],[8,7,6,5],[4,3,2,1]]` |
| 2 | Biên: ma trận rỗng và 1x1 | `[]` và `[[42]]` | `[]` và `[[42]]` |
| 3 | Ma trận chữ nhật số hàng lẻ 3x4 | `[[1,2,3,4],[5,6,7,8],[9,10,11,12]]` | `[[12,11,10,9],[8,7,6,5],[4,3,2,1]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

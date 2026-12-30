# Bài 128: Check if given matrix is Toeplitz matrix or not (Kiểm tra ma trận Toeplitz)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_128_check_if_given_matrix_is_toeplitz_matrix_or_not_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Một ma trận được gọi là **ma trận Toeplitz** (hay ma trận đường chéo hằng) nếu mọi đường chéo đi xuống từ trái sang phải đều chứa các phần tử có giá trị giống nhau. Hãy kiểm tra xem một ma trận số nguyên kích thước $M \times N$ cho trước có phải là ma trận Toeplitz hay không.

- **Đầu vào (Input):** Ma trận `mat` kích thước $M \times N$.
- **Đầu ra (Output):** Giá trị boolean `true` nếu là ma trận Toeplitz, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì tách từng đường chéo để duyệt riêng biệt, ta nhận thấy hai phần tử liên tiếp trên cùng một đường chéo chính/phụ luôn có tọa độ `(r, c)` và `(r - 1, c - 1)`. Do đó, ma trận là Toeplitz khi và chỉ khi với mọi `r >= 1` và `c >= 1`:
`mat[r][c] == mat[r - 1][c - 1]`.

Cấu trúc dữ liệu sử dụng: chỉ dùng trực tiếp `std::vector<std::vector<int>>` đầu vào mà không cần cấp phát thêm bộ nhớ phụ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu ma trận rỗng (hoặc có 0 cột), trả về `true`.
2. **Bước 2:** Duyệt chỉ số hàng `r` từ `1` đến `rows - 1`.
3. **Bước 3:** Với mỗi hàng `r`, duyệt chỉ số cột `c` từ `1` đến `cols - 1`:
   - Kiểm tra nếu `mat[r][c] != mat[r - 1][c - 1]`, trả về `false` ngay lập tức.
4. **Bước 4:** Nếu duyệt hết tất cả phần tử mà không có sai lệch nào, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi phần tử (trừ hàng 0 và cột 0) được kiểm tra đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 4x5 là Toeplitz hợp lệ | `[[3,7,0,9,8],[5,3,7,0,9],[6,5,3,7,0],[4,6,5,3,7]]` | `true` |
| 2 | Biên: ma trận rỗng, 1 hàng, 1 cột | `[]`, `[[1,2,3,4]]`, `[[1],[2],[3]]` | `true`, `true`, `true` |
| 3 | Ma trận 4x5 sai ở phần tử góc cuối `(3,4)` | `[[3,7,0,9,8],[5,3,7,0,9],[6,5,3,7,0],[4,6,5,3,8]]` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

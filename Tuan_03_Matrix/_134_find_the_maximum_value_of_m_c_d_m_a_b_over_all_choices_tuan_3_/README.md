# Bài 134: Find the maximum value of M[c][d] — M[a][b] over all choices of indexes (Tìm giá trị lớn nhất của M[c][d] - M[a][b] với c > a và d > b)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_134_find_the_maximum_value_of_m_c_d_m_a_b_over_all_choices_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước $M \times N$ (phổ biến là ma trận vuông $N \times N$). Hãy tìm giá trị lớn nhất của biểu thức:
$$M[c][d] - M[a][b]$$
với mọi bộ chỉ số hợp lệ thỏa mãn điều kiện $c > a$ và $d > b$.

- **Đầu vào (Input):** Ma trận 2 chiều `mat` kích thước $M \times N$.
- **Đầu ra (Output):** Giá trị nguyên lớn nhất của $M[c][d] - M[a][b]$ (trả về `INT_MIN` nếu kích thước nhỏ hơn $2 \times 2$).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt trâu 4 vòng lặp cho `(a, b, c, d)`, độ phức tạp sẽ là $O(M^2 N^2)$. Ta tối ưu xuống $O(M \cdot N)$ bằng **Quy hoạch động từ góc dưới-phải lên góc trên-trái**:
- Định nghĩa `maxRegion[i][j]` là phần tử lớn nhất trong ma trận con có góc trên-trái là `(i, j)` và góc dưới-phải là `(M-1, N-1)`.
- Với mỗi ô `(a, b) = (i, j)`, phần tử `M[c][d]` lớn nhất thỏa $c > i, d > j$ chính là `maxRegion[i + 1][j + 1]`. Do đó hiệu lớn nhất tại `(i, j)` là `maxRegion[i + 1][j + 1] - mat[i][j]`.
- Vì hàng `i` chỉ phụ thuộc vào hàng `i + 1`, ta dùng 2 mảng 1 chiều cuộn (`nextRowMax` và `currRowMax`) để giảm bộ nhớ phụ xuống chỉ còn $O(N)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu số hàng $< 2$ hoặc số cột $< 2$, trả về `INT_MIN`.
2. **Bước 2:** Khởi tạo `nextRowMax` cho hàng cuối cùng `M - 1` bằng cách quét từ phải sang trái: `nextRowMax[j] = max(mat[M - 1][j], nextRowMax[j + 1])`.
3. **Bước 3:** Duyệt ngược chỉ số hàng `i` từ `M - 2` về `0`:
   - Cập nhật cột cuối `currRowMax[N - 1] = max(mat[i][N - 1], nextRowMax[N - 1])`.
   - Duyệt ngược chỉ số cột `j` từ `N - 2` về `0`:
     - Tính ứng viên `nextRowMax[j + 1] - mat[i][j]` và cập nhật `maxVal`.
     - Tính `currRowMax[j] = max(mat[i][j], currRowMax[j + 1], nextRowMax[j])`.
   - Hoán đổi `nextRowMax` và `currRowMax`.
4. **Bước 4:** Trả về `maxVal`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N)$, mỗi ô của ma trận được xử lý đúng một lần trong thời gian hằng số $O(1)$.
- **Độ phức tạp không gian:** $O(N)$ cho hai mảng 1 chiều lưu giá trị lớn nhất của hàng hiện tại và hàng kế dưới.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận $5 \times 5$ kinh điển | `[[1,2,-1,-4,-20],[-8,-3,4,2,1],[3,8,6,1,3],[-4,-1,1,7,-6],[0,-4,10,-5,1]]` | `18` (`10 - (-8)`) |
| 2 | Ma trận giảm nghiêm ngặt (kết quả âm) | `[[9, 8, 7], [6, 5, 4], [3, 2, 1]]` | `-4` |
| 3 | Ma trận nhỏ nhất hợp lệ $2 \times 2$ | `[[1, 2], [3, 10]]` | `9` |
| 4 | Ma trận $1 \times 1$ (không đủ điều kiện $c > a, d > b$) | `[[42]]` | `INT_MIN` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

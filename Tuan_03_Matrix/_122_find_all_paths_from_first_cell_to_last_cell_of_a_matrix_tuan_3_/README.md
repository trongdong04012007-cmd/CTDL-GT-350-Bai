# Bài 122: Find all paths from first cell to last cell of a matrix (Tìm tất cả đường đi từ ô đầu tiên đến ô cuối cùng của ma trận)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_122_find_all_paths_from_first_cell_to_last_cell_of_a_matrix_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận kích thước $M \times N$. Hãy tìm và liệt kê tất cả các đường đi từ ô đầu tiên `(0, 0)` đến ô cuối cùng `(M - 1, N - 1)`, biết rằng từ mỗi ô `(i, j)` bạn chỉ có thể di chuyển **xuống dưới** `(i + 1, j)` hoặc **sang phải** `(i, j + 1)`.

- **Input:** Ma trận 2 chiều `mat` kích thước $M \times N$.
- **Output:** Danh sách toàn bộ các đường đi hợp lệ (mỗi đường đi là dãy giá trị các ô đi qua).

## 2. Ý tưởng & Cấu trúc dữ liệu
Bài toán là dạng liệt kê tổ hợp đường đi trên lưới nên phù hợp nhất với thuật toán **Tìm kiếm theo chiều sâu kết hợp Quay lui (DFS / Backtracking)**:
- Ta duy trì một mảng `currentPath` lưu đường đi từ `(0, 0)` đến ô đang xét `(i, j)`.
- Tại mỗi bước, có tối đa 2 nhánh rẽ: đi xuống `(i + 1, j)` và đi sang phải `(i, j + 1)`.
- Khi chạm đến đích `(M - 1, N - 1)`, ta lưu bản sao của `currentPath` vào danh sách kết quả `allPaths`. Sau khi quay lui ra khỏi ô `(i, j)`, ta loại bỏ phần tử cuối khỏi `currentPath`.

Cấu trúc dữ liệu: `std::vector<int>` cho đường đi hiện tại và `std::vector<std::vector<int>>` để lưu tất cả đường đi tìm được.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu ma trận rỗng thì trả về danh sách rỗng.
- **Bước 2:** Khởi tạo `currentPath` rỗng và gọi hàm đệ quy `findPathsHelper(mat, 0, 0, currentPath, allPaths)`.
- **Bước 3:** Trong `findPathsHelper`:
  - Thêm `mat[i][j]` vào cuối `currentPath`.
  - Nếu `i == rows - 1 && j == cols - 1`: thêm `currentPath` vào `allPaths`, gọi `currentPath.pop_back()` và trả về.
  - Nếu `i + 1 < rows`: gọi đệ quy sang `(i + 1, j)`.
  - Nếu `j + 1 < cols`: gọi đệ quy sang `(i, j + 1)`.
  - Gọi `currentPath.pop_back()` để trả lại trạng thái đường đi trước khi quay lui.
- **Bước 4:** Trả về `allPaths`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O\left((M + N) \cdot \binom{M + N - 2}{M - 1}\right)$ vì có đúng $\binom{M + N - 2}{M - 1}$ đường đi hợp lệ và mỗi đường đi có độ dài $M + N - 1$.
- **Độ phức tạp không gian:** $O(M + N)$ cho ngăn xếp đệ quy và `currentPath` (chưa tính $O\left((M + N) \cdot \binom{M + N - 2}{M - 1}\right)$ bộ nhớ dùng để lưu toàn bộ kết quả trả về).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận 3x3 chuẩn | `[[1,2,3], [4,5,6], [7,8,9]]` | 6 đường đi từ `1->4->7->8->9` đến `1->2->3->6->9` |
| 2 | Ma trận 2x3 có số âm và trùng lặp | `[[-1,0,2], [0,5,-1]]` | `[-1,0,5,-1]`, `[-1,0,5,-1]`, `[-1,0,2,-1]` |
| 3 | Trường hợp biên 1x1 | `[[7]]` | `[[7]]` |
| 4 | Trường hợp biên ma trận rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

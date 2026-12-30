# Bài 132: Find common elements present in all rows of a matrix (Tìm các phần tử chung trong mọi hàng của ma trận đã sắp xếp)

- **Tuần:** Tuần 3 — Matrix
- **Thư mục:** `_132_find_common_elements_present_in_all_rows_of_a_matrix_tuan_3_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận kích thước $M \times N$ trong đó **mỗi hàng đã được sắp xếp tăng dần** (không giảm). Hãy tìm tất cả các phần tử phân biệt xuất hiện trong mọi hàng của ma trận.

- **Đầu vào (Input):** Ma trận 2 chiều `mat` gồm $M$ hàng mà từng hàng được sắp xếp không giảm.
- **Đầu ra (Output):** Danh sách tăng dần các phần tử phân biệt có mặt trong tất cả $M$ hàng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Vì mỗi hàng đều đã được sắp xếp không giảm, ta có thể tối ưu bộ nhớ phụ xuống $O(M)$ bằng **kỹ thuật $M$ con trỏ (Multi-pointer Merge)** mà không cần dùng bảng băm:
- Dùng mảng `col` kích thước $M$, trong đó `col[i]` là chỉ số cột hiện tại đang xét của hàng `i`.
- Ở mỗi bước, lấy giá trị lớn nhất `currMax` trong số các phần tử mà `M` con trỏ đang đứng. Mọi phần tử nhỏ hơn `currMax` ở các hàng khác chắc chắn không thể xuất hiện ở hàng đang giữ `currMax` (do tính tăng dần), nên ta tịnh tiến các con trỏ đó lên cho tới khi gặp giá trị $\ge$ `currMax`.
- Nếu tất cả $M$ hàng đều dừng đúng ở `currMax`, ta ghi nhận `currMax` là một phần tử chung và tịnh tiến toàn bộ con trỏ qua hết các bản sao trùng lặp của `currMax`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra ma trận rỗng hoặc có hàng rỗng; nếu có thì trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo mảng `col` kích thước $M$ với toàn giá trị `0`.
3. **Bước 3:** Lặp vô hạn cho đến khi có một hàng duyệt hết:
   - Tìm `currMax = max(mat[i][col[i]])` với mọi `i` từ `0` đến `M - 1`.
   - Với mỗi hàng `i`, tăng `col[i]` chừng nào `mat[i][col[i]] < currMax`. Nếu bất kỳ hàng nào vượt quá độ dài cột, dừng thuật toán.
   - Kiểm tra xem mọi hàng có `mat[i][col[i]] == currMax` hay không.
   - Nếu đúng, thêm `currMax` vào `result`, sau đó tiếp tục tăng `col[i]` ở mọi hàng để bỏ qua các phần tử trùng với `currMax`.
4. **Bước 4:** Trả về danh sách `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \cdot N)$, vì trong mỗi bước lặp có ít nhất một con trỏ `col[i]` tăng lên tối thiểu 1 đơn vị, nên tổng số lần dịch chuyển con trỏ không vượt quá tổng số phần tử $M \cdot N$.
- **Độ phức tạp không gian:** $O(M)$ cho mảng con trỏ `col` (không tính mảng kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận sắp xếp theo hàng chuẩn | `[[1, 2, 3, 4, 5], [2, 4, 5, 8, 10], [3, 5, 7, 9, 11], [1, 3, 5, 7, 9]]` | `[5]` |
| 2 | Có số âm và phần tử trùng lặp trong hàng | `[[-10, -5, -5, 0, 2, 7], [-5, 0, 2, 2, 7, 9], [-20, -5, 0, 2, 2, 15]]` | `[-5, 0, 2]` |
| 3 | Không có phần tử chung | `[[1, 4, 7], [2, 5, 8], [3, 6, 9]]` | `[]` |
| 4 | Ma trận 1 hàng có phần tử trùng lặp | `[[1, 1, 2, 3, 3, 3]]` | `[1, 2, 3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

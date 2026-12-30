# Bài 206: Find Shortest path from source to destination in a matrix that satisfies given constraints (Tìm đường đi ngắn nhất trong ma trận thỏa mãn ràng buộc bước nhảy)

- **Tuần:** Tuần 6 — Queue (Matrix, Queue)
- **Thư mục:** `_206_find_shortest_path_from_source_to_destination_in_a_matr_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận số nguyên kích thước `M x N`. Tại ô `(r, c)` có giá trị `k = mat[r][c]`, ta chỉ được phép di chuyển **đúng `k` bước** theo một trong 4 hướng chính (Bắc, Nam, Tây, Đông): tới `(r - k, c)`, `(r + k, c)`, `(r, c - k)`, hoặc `(r, c + k)` sao cho ô mới vẫn nằm trong phạm vi ma trận. Hãy tìm **số bước di chuyển ít nhất** từ ô nguồn `(sr, sc)` tới ô đích `(dr, dc)`.

- **Đầu vào (Input):** Ma trận `mat`, tọa độ nguồn `(sr, sc)` và tọa độ đích `(dr, dc)`.
- **Đầu ra (Output):** Số bước ít nhất để đi từ `(sr, sc)` đến `(dr, dc)`, hoặc `-1` nếu không thể tới đích (hoặc đầu vào không hợp lệ).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Mỗi ô `(r, c)` trong ma trận là một đỉnh, các phép nhảy hợp lệ theo 4 hướng từ `(r, c)` là các cạnh có hướng với chi phí đồng nhất bằng `1`.
- Thuật toán **BFS** đảm bảo lần đầu tiên chạm đến `(dr, dc)` chính là đường đi có số lần nhảy ít nhất.
- **Cấu trúc dữ liệu:**
  - `std::queue<std::pair<int, int>>`: lưu các ô cần mở rộng theo thứ tự từng lớp khoảng cách.
  - `std::vector<std::vector<int>> dist`: lưu khoảng cách ngắn nhất từ nguồn tới từng ô (khởi tạo `-1` đại diện cho trạng thái chưa thăm).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra ma trận không rỗng và các tọa độ `(sr, sc)`, `(dr, dc)` nằm trong biên `[0..rows-1, 0..cols-1]`. Nếu sai, trả về `-1`.
2. **Bước 2:** Nếu `(sr, sc) == (dr, dc)`, trả về `0`.
3. **Bước 3:** Khởi tạo ma trận `dist` toàn `-1`, đặt `dist[sr][sc] = 0` và đưa `(sr, sc)` vào hàng đợi `q`.
4. **Bước 4:** Khi `q` chưa rỗng:
   - Lấy ô `(r, c)` từ đầu hàng đợi và đọc `stepLen = mat[r][c]`. Nếu `stepLen <= 0`, bỏ qua (không thể nhảy).
   - Xét 4 hướng: tính `(nr, nc) = (r + dRow[dir] * stepLen, c + dCol[dir] * stepLen)`.
   - Nếu `(nr, nc)` nằm trong biên và `dist[nr][nc] == -1`: gán `dist[nr][nc] = dist[r][c] + 1`. Nếu `(nr, nc) == (dr, dc)`, trả về `dist[nr][nc]` ngay lập tức; ngược lại đẩy `(nr, nc)` vào `q`.
5. **Bước 5:** Nếu hàng đợi rỗng mà chưa gặp đích, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$. Mỗi ô trong ma trận được thăm và đưa vào hàng đợi tối đa 1 lần, mỗi lần xét đúng 4 hướng nhảy.
- **Độ phức tạp không gian:** $O(M \times N)$ cho ma trận khoảng cách `dist` và hàng đợi `q`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận `4 x 4` tiêu chuẩn | `mat = [[2,1,2,1],[1,3,1,2],[2,1,1,2],[1,2,1,1]]`, `(0,0) -> (3,3)` | `4` (`(0,0)->(0,2)->(2,2)->(3,2)->(3,3)`) |
| 2 | Trường hợp biên: ma trận `1 x 1` và nguồn trùng đích | `1x1` (`[[5]]`) `(0,0)->(0,0)`; `3x3` `(1,2)->(1,2)` | `mat1x1 = 0`, `sameCell = 0` |
| 3 | Không thể tới đích (ô xuất phát bằng `0` hoặc bước nhảy vượt biên) | `3x3` với `mat[0][0] = 0`; `3x3` toàn số `5` | `blocked = -1`, `overshoot = -1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

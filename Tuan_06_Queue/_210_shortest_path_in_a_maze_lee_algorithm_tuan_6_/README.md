# Bài 210: Shortest path in a Maze | Lee algorithm (Đường đi ngắn nhất trong mê cung bằng thuật toán Lee)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_210_shortest_path_in_a_maze_lee_algorithm_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mê cung nhị phân kích thước $M \times N$, trong đó `1` là ô có thể đi qua và `0` là tường/vật cản. Cho ô xuất phát `(sr, sc)` và ô đích `(dr, dc)`. Hãy tìm độ dài đường đi ngắn nhất từ `(sr, sc)` đến `(dr, dc)` khi chỉ được phép di chuyển theo 4 hướng (lên, xuống, trái, phải) trên các ô có giá trị `1`. Nếu không tìm được đường đi, trả về `-1`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** **Thuật toán Lee** thực chất là thuật toán **Tìm kiếm theo chiều rộng (BFS)** trên lưới ô vuông. Do mỗi bước di chuyển đều có chi phí bằng `1`, BFS duyệt theo từng lớp khoảng cách tăng dần (`0, 1, 2, ...`), đảm bảo lần đầu tiên chạm tới ô đích `(dr, dc)` chính là đường đi ngắn nhất.
- **Cấu trúc dữ liệu:**
  - `std::queue<Cell>` lưu các ô biên đang xét (`r`, `c`, `dist`).
  - Ma trận `visited` kích thước $M \times N$ đánh dấu các ô đã đi qua.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra tính hợp lệ của ma trận, tọa độ nguồn `(sr, sc)` và đích `(dr, dc)`. Nếu ngoài biên hoặc ô nguồn/đích là tường (`0`), trả về `-1`.
2. **Bước 2:** Nếu `(sr, sc) == (dr, dc)`, trả về `0`.
3. **Bước 3:** Đánh dấu `visited[sr][sc] = true` và đẩy `{sr, sc, 0}` vào hàng đợi `q`.
4. **Bước 4:** Trong khi `q` còn phần tử, lấy ô `cur` ở đầu hàng đợi ra.
5. **Bước 5:** Thử 4 hướng lân cận `(nr, nc)`. Nếu ô nằm trong biên, `maze[nr][nc] == 1` và chưa thăm:
   - Nếu `(nr, nc) == (dr, dc)`, trả về `cur.dist + 1`.
   - Ngược lại, đánh dấu `visited[nr][nc] = true` và đẩy `{nr, nc, cur.dist + 1}` vào `q`.
6. **Bước 6:** Nếu duyệt hết hàng đợi mà không gặp đích, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$, mỗi ô của mê cung được xét và đưa vào hàng đợi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(M \times N)$ cho bảng `visited` và hàng đợi `std::queue`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mê cung 10×10 chuẩn của thuật toán Lee | Ma trận 10×10, từ `(0, 0)` đến `(7, 5)` | `12` |
| 2 | Tường ngăn cách hoàn toàn hai bên | Ma trận 3×3 có cột giữa toàn `0`, từ `(0, 0)` đến `(2, 2)` | `-1` |
| 3 | Nguồn trùng đích và nguồn là ô bị chặn | Ma trận 2×2, `(0, 0) -> (0, 0)` và `(1, 0) -> (1, 1)` | `0` và `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

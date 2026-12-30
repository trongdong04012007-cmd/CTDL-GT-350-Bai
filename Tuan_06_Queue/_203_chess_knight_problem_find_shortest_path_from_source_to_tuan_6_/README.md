# Bài 203: Chess Knight Problem — Find Shortest path from source to destination (Bài toán quân Mã — Tìm đường đi ngắn nhất từ nguồn đến đích)

- **Tuần:** Tuần 6 — Queue (Graphs, Matrix, Queue)
- **Thư mục:** `_203_chess_knight_problem_find_shortest_path_from_source_to_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Trên một bàn cờ vuông kích thước `N x N` (các ô đánh chỉ số từ `0` đến `N - 1`), một quân Mã đang đứng ở tọa độ xuất phát `(sx, sy)` và cần di chuyển đến tọa độ đích `(tx, ty)`. Theo luật cờ vua, từ ô `(x, y)` quân Mã có thể nhảy theo hình chữ L đến tối đa 8 ô lân cận: `(x ± 2, y ± 1)` và `(x ± 1, y ± 2)` miễn là nằm trong phạm vi bàn cờ.

- **Đầu vào (Input):** Kích thước bàn cờ `n`, tọa độ nguồn `(sx, sy)` và tọa độ đích `(tx, ty)`.
- **Đầu ra (Output):** Số bước nhảy ít nhất để quân Mã đi từ nguồn đến đích, hoặc `-1` nếu tọa độ không hợp lệ hoặc không thể tới đích.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Mỗi ô trên bàn cờ là một đỉnh của đồ thị không trọng số, và mỗi bước nhảy hợp lệ là một cạnh có độ dài `1`.
- Vì chi phí mỗi bước là đồng nhất (`1`), thuật toán **BFS** bảo đảm lần đầu tiên quân Mã chạm ô đích sẽ có số bước đi là nhỏ nhất.
- **Cấu trúc dữ liệu:**
  - `struct KnightNode`: lưu `(x, y, dist)` (tọa độ và số bước tính từ nguồn).
  - `std::queue<KnightNode>`: hàng đợi cho BFS.
  - `std::vector<std::vector<bool>> visited`: đánh dấu các ô đã đi qua để không lặp lại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra tính hợp lệ của `n`, `(sx, sy)` và `(tx, ty)`. Nếu nằm ngoài biên `[0, n - 1]`, trả về `-1`.
2. **Bước 2:** Nếu `(sx, sy) == (tx, ty)`, trả về `0`.
3. **Bước 3:** Khởi tạo ma trận `visited` toàn `false`, hàng đợi `q`, đánh dấu `visited[sx][sy] = true` và đẩy `{sx, sy, 0}` vào `q`.
4. **Bước 4:** Khi `q` chưa rỗng, lấy nút đầu `cur` ra khỏi hàng đợi và thử 8 hướng nhảy `(nx, ny) = (cur.x + dx[i], cur.y + dy[i])`:
   - Nếu `(nx, ny)` nằm trong bàn cờ và chưa thăm:
     - Nếu `(nx, ny) == (tx, ty)`, trả về `cur.dist + 1`.
     - Ngược lại, đánh dấu `visited[nx][ny] = true` và đẩy `{nx, ny, cur.dist + 1}` vào `q`.
5. **Bước 5:** Nếu hàng đợi cạn mà không đến được đích, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N^2)$. Trong trường hợp xấu nhất, quân Mã thăm toàn bộ $N^2$ ô trên bàn cờ, mỗi ô xét tối đa $8$ bước nhảy.
- **Độ phức tạp không gian:** $O(N^2)$ cho ma trận `visited` kích thước `N x N` và hàng đợi `q`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Bàn cờ `8 x 8` từ góc tới góc đối diện | `N = 8`, `src = (0, 7)`, `dest = (7, 0)` | `6` |
| 2 | Nguồn trùng đích và 2 ô chéo kề góc trên bàn cờ `8 x 8` | `N = 8`: `(3, 3) -> (3, 3)` và `(0, 0) -> (1, 1)` | `same = 0`, `diag = 4` |
| 3 | Ô tâm `(1, 1)` trên bàn cờ `3 x 3` (bất khả thi) và tọa độ ngoài biên | `N = 3`: `(0, 0) -> (1, 1)`; `N = 8`: `(-1, 0) -> (7, 7)` | `center3x3 = -1`, `invalid = -1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

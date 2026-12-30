# Bài 207: Count the number of islands (Đếm số lượng đảo trong ma trận nhị phân)

- **Tuần:** Tuần 6 — Queue (Matrix, Queue)
- **Thư mục:** `_207_count_the_number_of_islands_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận nhị phân kích thước `M x N`, trong đó `1` biểu diễn đất liền và `0` biểu diễn nước. Một **hòn đảo** là một nhóm các ô `1` liên thông với nhau theo **8 hướng** (ngang, dọc và đường chéo; hàm cũng hỗ trợ tùy chọn `eightDirectional = false` cho chế độ 4 hướng). Hãy đếm tổng số hòn đảo có trong ma trận.

- **Đầu vào (Input):** Ma trận nhị phân `grid` kích thước `M x N` và cờ `eightDirectional` (mặc định `true`).
- **Đầu ra (Output):** Số nguyên là số lượng hòn đảo trong ma trận.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Bài toán tương đương với việc **đếm số thành phần liên thông** gồm các ô giá trị `1` trên đồ thị lưới 2D.
- Ta duyệt từng ô `(r, c)` của ma trận: mỗi khi gặp một ô đất liền `1` chưa được thăm, ta tăng bộ đếm `islands` lên `1`, rồi chạy **BFS** từ ô đó để đánh dấu toàn bộ các ô `1` cùng hòn đảo.
- **Cấu trúc dữ liệu:**
  - `std::queue<std::pair<int, int>>`: hàng đợi phục vụ duyệt BFS loang trên lưới.
  - `std::vector<std::vector<bool>> visited`: đánh dấu các ô đã thăm (giữ nguyên dữ liệu ma trận đầu vào).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu ma trận rỗng (`grid.empty()` hoặc `grid[0].empty()`), trả về `0`.
2. **Bước 2:** Chuẩn bị bảng dịch chuyển 8 hướng (hoặc 4 hướng nếu `eightDirectional == false`), ma trận `visited` toàn `false` và `islands = 0`.
3. **Bước 3:** Duyệt qua mọi ô `(r, c)` của ma trận:
   - Nếu `grid[r][c] == 1 && !visited[r][c]`:
     - Tăng `islands` lên `1`.
     - Đánh dấu `visited[r][c] = true` và đẩy `(r, c)` vào hàng đợi `q`.
4. **Bước 4:** Khi `q` chưa rỗng, lấy `(cr, cc)` ra và kiểm tra các ô lân cận `(nr, nc)` hợp lệ: nếu `grid[nr][nc] == 1 && !visited[nr][nc]`, đánh dấu đã thăm và đẩy vào `q`.
5. **Bước 5:** Sau khi duyệt hết toàn bộ ma trận, trả về `islands`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$. Mỗi ô trong ma trận được xét tối đa một lần trong vòng lặp ngoài và được đưa vào/lấy ra khỏi hàng đợi tối đa một lần (mỗi lần kiểm tra hằng số 8 hoặc 4 ô kề).
- **Độ phức tạp không gian:** $O(M \times N)$ cho ma trận `visited` và hàng đợi `q` (trường hợp xấu nhất toàn bộ ma trận là `1`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Ma trận `5 x 5` có đảo nối chéo | Ma trận `5x5`: `[[1,1,0,0,0],[0,1,0,0,1],[1,0,0,1,1],[0,0,0,0,0],[1,0,1,0,1]]` | `8 hướng: 5`, `4 hướng: 6` |
| 2 | Trường hợp biên: rỗng, toàn nước, toàn đất liền | `empty`; `3x4` toàn `0`; `3x4` toàn `1` | `empty = 0`, `water = 0`, `land = 1` |
| 3 | Ma trận bàn cờ `3 x 3` và ô đơn `1 x 1` | `[[1,0,1],[0,1,0],[1,0,1]]` và `[[1]]` | `checker (8h) = 1`, `checker (4h) = 5`, `1x1 = 1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

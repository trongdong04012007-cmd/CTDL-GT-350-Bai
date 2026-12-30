# Bài 201: Minimum number of throws required to win Snake and Ladder game (Số lần tung xúc xắc ít nhất để thắng trò chơi Rắn và Thang)

- **Tuần:** Tuần 6 — Queue (Graphs, Queue)
- **Thư mục:** `_201_minimum_number_of_throws_required_to_win_snake_and_ladd_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một bàn cờ Rắn và Thang (Snake and Ladder) gồm `N` ô đánh số từ `1` đến `N`. Người chơi bắt đầu tại ô `1` và muốn đi tới ô đích `N`. Ở mỗi lượt, người chơi tung một viên xúc xắc 6 mặt (giá trị từ `1` đến `6`) để tiến thêm số ô tương ứng. Nếu ô đáp xuống có chân thang hoặc đầu rắn, người chơi lập tức di chuyển đến ô đích của thang/rắn đó.

- **Đầu vào (Input):** Số ô `n`, danh sách các thang `ladders` (cặp `(u, v)` với `u < v`) và danh sách các con rắn `snakes` (cặp `(u, v)` với `u > v`).
- **Đầu ra (Output):** Số lần tung xúc xắc ít nhất để đến ô `n`, hoặc `-1` nếu không thể đến đích.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Có thể mô hình hóa bàn cờ thành một **đồ thị có hướng không trọng số**:
  - Mỗi ô `1..n` là một đỉnh.
  - Từ đỉnh `cell`, với mỗi mặt xúc xắc `dice` từ `1..6`, ta có cạnh đi tới `dest`, trong đó `dest = boardMove[cell + dice]` nếu ô `cell + dice` có thang/rắn, ngược lại `dest = cell + dice`.
- Vì mỗi bước tung xúc xắc có chi phí bằng `1`, bài toán tìm số lần tung ít nhất chính là **tìm đường đi ngắn nhất từ đỉnh `1` đến đỉnh `n`**, giải tối ưu bằng **BFS**.
- **Cấu trúc dữ liệu:**
  - `std::vector<int> boardMove`: ánh xạ nhảy tức thì cho thang và rắn.
  - `std::queue<std::pair<int, int>>`: lưu trạng thái `(cell, throws)`.
  - `std::vector<bool> visited`: tránh thăm lại cùng một ô nhiều lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `n <= 1`, trả về `0` (đã đứng ở đích).
2. **Bước 2:** Khởi tạo mảng `boardMove` kích thước `n + 1` toàn `-1`. Cập nhật `boardMove[u] = v` cho toàn bộ thang và rắn.
3. **Bước 3:** Khởi tạo `visited` toàn `false` và hàng đợi `q`. Đánh dấu `visited[1] = true` và đưa `(1, 0)` vào `q`.
4. **Bước 4:** Khi `q` chưa rỗng:
   - Lấy phần tử đầu `(cell, throws)`.
   - Nếu `cell == n`, trả về `throws` ngay lập tức (do BFS đảm bảo lần đầu chạm đích là ngắn nhất).
   - Xét `dice` từ `1` đến `6`: tính `nextCell = cell + dice`. Nếu `nextCell > n` thì dừng vòng lặp `dice`.
   - Tính `dest = (boardMove[nextCell] != -1) ? boardMove[nextCell] : nextCell`. Nếu `!visited[dest]`, đánh dấu `visited[dest] = true` và đưa `(dest, throws + 1)` vào `q`.
5. **Bước 5:** Nếu duyệt hết hàng đợi mà chưa gặp `n`, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$. Mỗi ô từ `1` đến `N` được đưa vào hàng đợi tối đa 1 lần, và mỗi ô xét tối đa `6` giá trị xúc xắc nên tổng số phép toán tỉ lệ với $6N = O(N)$.
- **Độ phức tạp không gian:** $O(N)$ cho các mảng `boardMove`, `visited` và hàng đợi `q`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Bàn cờ 30 ô kinh điển có cả thang và rắn | `N = 30`, thang `(3->22, 5->8, 11->26, 20->29)`, rắn `(27->1, 21->9, 17->4, 19->7)` | `3` (lộ trình: `1 -> 3(22) -> 28 -> 30`) |
| 2 | Bàn cờ 100 ô không có rắn/thang và trường hợp biên `N = 1` | `N = 100` (rỗng thang/rắn) và `N = 1` | `N = 100 -> 17`, `N = 1 -> 0` |
| 3 | Bàn cờ bị khóa hoàn toàn (không thể tới đích) | `N = 15`, các ô `2..7` đều có rắn quay về `1` | `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

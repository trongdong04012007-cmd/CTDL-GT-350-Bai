# Bài 211: Find shortest distance of every cell from landmine in a Maze (Tìm khoảng cách ngắn nhất từ mọi ô tới mìn gần nhất)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_211_find_shortest_distance_of_every_cell_from_landmine_in_a_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mê cung kích thước $M \times N$ gồm các ký tự:
- `'O'`: ô trống có thể đi qua.
- `'M'`: ô chứa mìn (landmine).
- `'X'`: ô tường bị chặn (không thể đi qua).

Hãy tính khoảng cách đường đi ngắn nhất (di chuyển 4 hướng) từ mỗi ô `'O'` đến ô `'M'` gần nhất. Quy ước đầu ra:
- Ô `'M'` có khoảng cách `0`.
- Ô `'X'` hoặc ô `'O'` không có đường đi tới bất kỳ quả mìn nào có giá trị `-1`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Thay vì chạy BFS riêng lẻ từ từng ô `'O'` (tốn kém thời gian), ta sử dụng **BFS đa nguồn (Multi-source BFS)** xuất phát đồng thời từ tất cả các ô `'M'`. Nhờ cơ chế duyệt theo từng lớp khoảng cách của hàng đợi, lần đầu tiên một ô `'O'` được chạm tới chính là khoảng cách ngắn nhất đến quả mìn gần nhất.
- **Cấu trúc dữ liệu:**
  - `std::queue<std::pair<int, int>>` lưu tọa độ các ô cần mở rộng.
  - Ma trận `dist` kích thước $M \times N$ khởi tạo toàn bộ là `-1` (vừa lưu khoảng cách kết quả, vừa đóng vai trò đánh dấu đã thăm).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra ma trận rỗng; khởi tạo ma trận `dist` kích thước $M \times N$ với giá trị `-1`.
2. **Bước 2:** Duyệt qua toàn bộ mê cung; với mỗi ô có ký tự `'M'`, đặt `dist[r][c] = 0` và đẩy `(r, c)` vào hàng đợi `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng, lấy tọa độ `(r, c)` ở đầu hàng đợi ra.
4. **Bước 4:** Duyệt 4 ô lân cận `(nr, nc)` xung quanh `(r, c)`. Nếu `(nr, nc)` nằm trong biên, là ô `'O'` và `dist[nr][nc] == -1`:
   - Cập nhật `dist[nr][nc] = dist[r][c] + 1`.
   - Đẩy `(nr, nc)` vào hàng đợi `q`.
5. **Bước 5:** Sau khi `q` rỗng, trả về ma trận `dist`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$ vì mỗi ô của mê cung được thăm và đẩy vào hàng đợi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(M \times N)$ cho ma trận kết quả `dist` và hàng đợi `std::queue`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Mê cung 6×5 chuẩn có nhiều mìn và tường | Ma trận 6×5 trong `main.cpp` | Ma trận khoảng cách từ `0` đến `4`, tường `'X'` là `-1` |
| 2 | Mê cung 2×2 không có quả mìn nào | `{{'O','O'}, {'X','O'}}` | `{{-1,-1}, {-1,-1}}` |
| 3 | Ô `'O'` ở góc trên phải bị tường `'X'` cô lập | `{{'M','X','O'}, {'X','X','X'}, {'O','O','M'}}` | Ô `(0, 2)` nhận `-1`, các ô hàng dưới nhận `2, 1, 0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

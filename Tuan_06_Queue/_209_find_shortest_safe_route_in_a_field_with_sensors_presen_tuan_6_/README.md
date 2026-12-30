# Bài 209: Find shortest safe route in a field with sensors present (Tìm đường đi ngắn nhất an toàn trên cánh đồng có cảm biến)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_209_find_shortest_safe_route_in_a_field_with_sensors_presen_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một ma trận nhị phân kích thước $M \times N$ biểu diễn một cánh đồng, trong đó:
- Giá trị `0` biểu thị ô có đặt cảm biến (nguy hiểm).
- Giá trị `1` biểu thị ô trống.

Mỗi cảm biến tại ô `(r, c)` sẽ vô hiệu hóa chính nó và **8 ô lân cận** (theo hàng ngang, cột dọc và đường chéo). Người di chuyển chỉ có thể đi theo **4 hướng** (lên, xuống, trái, phải) qua các ô an toàn.

**Yêu cầu:**
- **Input:** Ma trận `field` kích thước $M \times N$ gồm các giá trị `0` và `1`.
- **Output:** Độ dài đường đi ngắn nhất (số bước di chuyển) từ bất kỳ ô an toàn nào ở cột đầu tiên (`c = 0`) tới bất kỳ ô an toàn nào ở cột cuối cùng (`c = N - 1`). Trả về `-1` nếu không tồn tại đường đi hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tiền xử lý vùng nguy hiểm:** Dùng mảng đánh dấu 2 chiều `safe[M][N]` khởi tạo toàn bộ là `true`. Duyệt toàn bộ ma trận: khi gặp ô có giá trị `0`, đánh dấu ô đó và tối đa 8 ô lân cận là `false`.
- **Tìm đường đi ngắn nhất bằng BFS đa nguồn (Multi-source BFS):** Vì mọi ô an toàn ở cột đầu tiên đều có thể là điểm xuất phát với khoảng cách ban đầu là `0`, ta đưa đồng thời tất cả các ô an toàn ở cột `0` vào hàng đợi `std::queue<Cell>`.
- **Mảng `visited[M][N]`:** Đảm bảo mỗi ô chỉ được thăm tối đa một lần, giúp BFS tìm được số bước tối thiểu ngay khi chạm tới cột cuối cùng `N - 1`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra biên):** Nếu ma trận rỗng hoặc số cột bằng `0`, trả về `-1`.
2. **Bước 2 (Đánh dấu ô nguy hiểm):** Khởi tạo ma trận `safe` toàn `true`. Duyệt mọi ô `(r, c)`; nếu `field[r][c] == 0`, đặt `safe[r][c] = false` và đánh dấu `false` cho cả 8 ô xung quanh nếu còn nằm trong biên.
3. **Bước 3 (Khởi tạo BFS đa nguồn):** Tạo hàng đợi `q` và mảng `visited`. Với mỗi hàng `r` mà `safe[r][0] == true`, nếu `cols == 1` thì trả về `0` ngay; ngược lại đẩy `(r, 0, dist = 0)` vào `q` và đánh dấu đã thăm.
4. **Bước 4 (Lan truyền BFS):** Trong khi `q` chưa rỗng, lấy phần tử đầu `(r, c, dist)` và xét 4 ô lân cận `(nr, nc)` hợp lệ, an toàn và chưa thăm:
   - Nếu `nc == cols - 1`, trả về `dist + 1`.
   - Ngược lại, đánh dấu `visited[nr][nc] = true` và đẩy `(nr, nc, dist + 1)` vào hàng đợi.
5. **Bước 5 (Kết thúc):** Nếu hàng đợi cạn mà chưa tới được cột cuối, trả về `-1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(M \times N)$
  - Tiền xử lý cảm biến duyệt mỗi ô và tối đa 8 ô lân cận mất $O(M \times N)$.
  - BFS thăm mỗi ô trong ma trận tối đa 1 lần, mỗi lần xét 4 hướng mất $O(M \times N)$.
- **Độ phức tạp không gian:** $O(M \times N)$ cho các mảng `safe`, `visited` và hàng đợi `q` trong trường hợp xấu nhất.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Lưới 7x6 có nhiều cảm biến buộc đi đường vòng | Lưới 7x6, cảm biến tại `(0,4)`, `(2,0)`, `(4,1)`, `(6,4)` | `7` |
| 2 | Cảm biến ở tâm lưới 3x3 chặn kín toàn bộ đường đi | Lưới 3x3, cảm biến tại `(1,1)` | `-1` |
| 3 | Trường hợp biên lưới 1x1 an toàn | `[[1]]` | `0` |
| 4 | Lưới 4x4 có cảm biến ở góc `(0,0)` | Lưới 4x4, cảm biến tại `(0,0)` | `3` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

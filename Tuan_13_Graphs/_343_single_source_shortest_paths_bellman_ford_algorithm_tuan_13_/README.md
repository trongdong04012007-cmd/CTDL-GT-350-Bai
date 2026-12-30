# Bài 343: Single-Source Shortest Paths — Bellman Ford Algorithm (Đường đi ngắn nhất từ một nguồn — Thuật toán Bellman-Ford)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_343_single_source_shortest_paths_bellman_ford_algorithm_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị có hướng, có trọng số gồm $V$ đỉnh (đánh số từ $0$ đến $V - 1$) và $E$ cạnh (trọng số có thể âm), cùng một đỉnh nguồn `src`. Yêu cầu tìm độ dài đường đi ngắn nhất từ `src` tới tất cả các đỉnh còn lại và khôi phục đường đi, đồng thời phát hiện nếu tồn tại chu trình có tổng trọng số âm đi tới được từ `src`.

- **Đầu vào (Input):** Số đỉnh $V$, danh sách cạnh `edges` (gồm `u, v, w`), đỉnh nguồn `src`.
- **Đầu ra (Output):** Giá trị boolean cho biết có hợp lệ hay không (`false` nếu có chu trình âm), mảng khoảng cách `dist` và mảng truy vết `parent`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán Bellman-Ford dựa trên **Quy hoạch động (Dynamic Programming)**:
- Một đường đi đơn ngắn nhất bất kỳ trong đồ thị $V$ đỉnh có tối đa $V - 1$ cạnh.
- Sử dụng danh sách cạnh `std::vector<Edge>` (mỗi phần tử gồm `u`, `v`, `w`), mảng `dist` kiểu `long long` (với `INF = 10^18` để tránh tràn số khi cộng trọng số) và mảng `parent` kiểu `int` để truy vết.
- Qua tối đa $V - 1$ lượt nới lỏng (relaxation) toàn bộ tập cạnh, giá trị `dist[v]` hội tụ về đường đi ngắn nhất. Nếu ở lượt thứ $V$ vẫn còn cạnh có thể nới lỏng, chứng tỏ tồn tại chu trình âm đi tới được từ `src`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Gán `dist[i] = INF` và `parent[i] = -1` với mọi đỉnh $i \in [0, V-1]$. Đặt `dist[src] = 0`.
2. **Bước 2 (Nới lỏng $V - 1$ lần):** Lặp $V - 1$ lần. Trong mỗi lượt, duyệt từng cạnh $(u, v, w)$: nếu `dist[u] != INF` và `dist[u] + w < dist[v]`, cập nhật `dist[v] = dist[u] + w` và `parent[v] = u`. Nếu cả lượt không có cập nhật nào thì dừng sớm.
3. **Bước 3 (Kiểm tra chu trình âm):** Duyệt lại toàn bộ các cạnh một lần nữa (lượt thứ $V$). Nếu còn cạnh thỏa `dist[u] != INF && dist[u] + w < dist[v]`, trả về `false`.
4. **Bước 4 (Truy vết đường đi):** Với một đỉnh đích `target`, đi ngược theo mảng `parent` về `src` rồi đảo ngược danh sách để thu được đường đi ngắn nhất.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(V \cdot E)$ do duyệt toàn bộ $E$ cạnh tối đa $V$ lần.
- **Độ phức tạp không gian:** $O(V + E)$ để lưu danh sách cạnh, mảng `dist` và mảng `parent`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị có trọng số âm, không chu trình âm | `V=5, E=8, src=0`, các cạnh có trọng số âm `-1, -3` | `ok=true`, `dist=[0, -1, 2, -2, 1]`, đường đi tới 3: `[0, 1, 4, 3]` |
| 2 | Đồ thị có chu trình âm `1->2->3->1` | `V=4, E=4, src=0`, chu trình tổng `-3` | `ok=false` |
| 3 | Đồ thị không liên thông & đồ thị 1 đỉnh | `V=4, E=2, src=0` và `V=1, E=0, src=0` | `ok=true, [0, 5, INF, INF]` và `ok=true, [0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

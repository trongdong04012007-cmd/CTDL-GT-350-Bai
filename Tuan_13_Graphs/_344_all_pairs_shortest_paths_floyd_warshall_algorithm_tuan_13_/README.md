# Bài 344: All-Pairs Shortest Paths — Floyd Warshall Algorithm (Đường đi ngắn nhất giữa mọi cặp đỉnh — Thuật toán Floyd-Warshall)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_344_all_pairs_shortest_paths_floyd_warshall_algorithm_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị có hướng, có trọng số gồm $V$ đỉnh (biểu diễn dưới dạng ma trận kề, trọng số cạnh có thể âm). Yêu cầu tìm độ dài đường đi ngắn nhất giữa **mọi cặp đỉnh** $(i, j)$, hỗ trợ khôi phục đường đi và phát hiện chu trình âm trong đồ thị.

- **Đầu vào (Input):** Số đỉnh $V$ và ma trận trọng số `graph` kích thước $V \times V$ (không có cạnh thì giá trị là `INF`).
- **Đầu ra (Output):** Giá trị boolean (`false` nếu có chu trình âm), ma trận khoảng cách ngắn nhất `dist` và ma trận `nextHop` để truy vết đường đi.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thuật toán Floyd-Warshall áp dụng **Quy hoạch động**:
- Gọi $dist[i][j]$ là độ dài đường đi ngắn nhất từ $i$ đến $j$ chỉ sử dụng các đỉnh trung gian thuộc tập $\{0, 1, \dots, k\}$.
- Khi xét thêm đỉnh trung gian $k$, ta kiểm tra xem việc đi vòng qua $k$ (`dist[i][k] + dist[k][j]`) có ngắn hơn `dist[i][j]` hiện tại hay không.
- Sử dụng ma trận 2 chiều `std::vector<std::vector<long long>>` cho `dist` (với `INF = 10^15`) và `std::vector<std::vector<int>>` cho `nextHop` (lưu đỉnh kế tiếp trên đường đi từ $i$ đến $j$).
- Sau khi hoàn tất, nếu tồn tại đỉnh $i$ sao cho `dist[i][i] < 0`, đồ thị chứa chu trình âm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Sao chép `graph` sang `dist`, gán `dist[i][i] = 0`. Với các cạnh trực tiếp $(i, j)$ có trọng số hữu hạn, gán `nextHop[i][j] = j`, ngược lại gán `-1`.
2. **Bước 2 (Quy hoạch động qua $k$):** Chạy ba vòng lặp lồng nhau với $k$ ở ngoài cùng ($k, i, j \in [0, V - 1]$). Nếu `dist[i][k] != INF` và `dist[k][j] != INF` và `dist[i][k] + dist[k][j] < dist[i][j]`, cập nhật `dist[i][j] = dist[i][k] + dist[k][j]` và `nextHop[i][j] = nextHop[i][k]`.
3. **Bước 3 (Kiểm tra chu trình âm):** Duyệt $i$ từ $0$ đến $V - 1$. Nếu `dist[i][i] < 0`, trả về `false`.
4. **Bước 4 (Khôi phục đường đi):** Bắt đầu từ `curr = u`, liên tục nhảy `curr = nextHop[curr][v]` cho đến khi gặp `v`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(V^3)$ do ba vòng lặp lồng nhau qua $k, i, j$.
- **Độ phức tạp không gian:** $O(V^2)$ để lưu trữ ma trận `dist` và `nextHop`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị 4 đỉnh có trọng số âm, không chu trình âm | `V=4`, các cạnh `(0,2,-2), (1,0,4), (1,2,3), (2,3,2), (3,1,-1)` | `ok=true`, `dist[0][1]=-1`, đường đi `0->1`: `[0, 2, 3, 1]` |
| 2 | Đồ thị có chu trình âm `0->1->2->0` | `V=3`, các cạnh `(0,1,1), (1,2,-2), (2,0,-1)` | `ok=false` |
| 3 | Đồ thị không liên thông và đồ thị 1 đỉnh | `V=3` (chỉ có cạnh `0->1:7`) và `V=1` | `ok=true, dist[0][2]=INF` và `ok=true, dist[0][0]=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

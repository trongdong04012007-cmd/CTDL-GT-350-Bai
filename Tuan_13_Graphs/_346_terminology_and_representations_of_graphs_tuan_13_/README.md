# Bài 346: Terminology and Representations of Graphs (Thuật ngữ và các cách biểu diễn đồ thị)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_346_terminology_and_representations_of_graphs_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Minh họa các thuật ngữ nền tảng của lý thuyết đồ thị (đỉnh, cạnh, đồ thị có hướng/vô hướng, có trọng số/không trọng số, bậc vào `in-degree`, bậc ra `out-degree`) và cài đặt đồng thời 3 cách biểu diễn chuẩn của đồ thị: **Danh sách cạnh (Edge List)**, **Ma trận kề (Adjacency Matrix)** và **Danh sách kề (Adjacency List)**.

- **Đầu vào (Input):** Số đỉnh $V$, loại đồ thị (`directed`), và tập các cạnh `(u, v, weight)`.
- **Đầu ra (Output):** Cấu trúc biểu diễn đồ thị nhất quán qua cả 3 dạng cùng kết quả truy vấn bậc đỉnh, kiểm tra cạnh và trọng số.

## 2. Ý tưởng & Cấu trúc dữ liệu
Lớp `GraphRepresentations` duy trì đồng bộ 3 cấu trúc dữ liệu:
1. **Danh sách cạnh (`std::vector<Edge>`):** Lưu trực tiếp các bộ `(u, v, w)`, thuận tiện cho thuật toán sắp xếp cạnh như Kruskal hoặc Bellman-Ford.
2. **Ma trận kề (`std::vector<std::vector<int>>`):** Kích thước $V \times V$, giá trị `NO_EDGE` (`INT_MIN`) biểu thị không có cạnh (cho phép phân biệt rõ cạnh trọng số `0` hoặc âm). Cho phép kiểm tra cạnh `(u, v)` trong $O(1)$.
3. **Danh sách kề (`std::vector<std::vector<std::pair<int, int>>>`):** Mỗi đỉnh lưu danh sách các cặp `(v, weight)` kề với nó, tối ưu cho đồ thị thưa và các thuật toán duyệt BFS/DFS.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Cấp phát ma trận $V \times V$ với toàn bộ ô bằng `NO_EDGE`, danh sách kề gồm $V$ vector rỗng và danh sách cạnh rỗng.
2. **Bước 2 (Thêm cạnh):** Với cạnh `(u, v, weight)`, thêm vào `edgeList`, gán `adjMatrix[u][v] = weight` và đẩy `(v, weight)` vào `adjList[u]`. Nếu là đồ thị vô hướng (`!directed` và `u != v`), cập nhật thêm chiều đối xứng `v -> u` trong ma trận kề và danh sách kề.
3. **Bước 3 (Truy vấn thuật ngữ đồ thị):** Tính `outDegree(u)` qua kích thước `adjList[u]`; tính `inDegree(v)` bằng cách đếm số hàng $i$ có `adjMatrix[i][v] != NO_EDGE`.
4. **Bước 4 (Kiểm tra tính nhất quán):** Đối chiếu kết quả `hasEdgeMatrix(u, v)` và `hasEdgeList(u, v)` trên cùng bộ dữ liệu.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Thêm cạnh: $O(1)$.
  - Kiểm tra cạnh `(u, v)`: $O(1)$ với ma trận kề, $O(\deg(u))$ với danh sách kề, $O(E)$ với danh sách cạnh.
- **Độ phức tạp không gian:** $O(V^2 + E)$ khi lưu đồng thời cả ma trận kề và danh sách kề/danh sách cạnh.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị vô hướng không trọng số | `V=4`, các cạnh `(0,1), (0,2), (1,2), (2,3)` | `deg(2)=3`, ma trận đối xứng, `hasEdge(3,2)=true` |
| 2 | Đồ thị có hướng có trọng số | `V=4`, các cạnh `(0,1,5), (0,2,10), (1,3,-3), (2,3,2)` | `outDeg(0)=2, inDeg(0)=0, inDeg(3)=2, w(1->3)=-3` |
| 3 | Đồ thị toàn đỉnh cô lập & đồ thị rỗng | `V=3, E=0` và `V=0` | Mọi bậc bằng `0` với `V=3`; `V=0, E=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

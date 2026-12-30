# Bài 350: Graph Implementation in Java using Collections (Cài đặt đồ thị bằng cấu trúc tập hợp)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_350_graph_implementation_in_java_using_collections_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Bài toán yêu cầu cài đặt cấu trúc dữ liệu đồ thị (Graph) bằng danh sách kề sử dụng các cấu trúc tập hợp (Collections). Nguyên bản bài tập tham khảo `List` / `ArrayList` trong Java Collections; ở phiên bản C++11 này, ta sử dụng tương đương hoàn toàn bằng `std::vector<std::vector<Edge>>` trong thư viện chuẩn STL để biểu diễn cả:
- Đồ thị có hướng / vô hướng.
- Đồ thị không trọng số / có trọng số.

**Đầu vào (Input):** Số đỉnh $V$, cờ phân biệt có hướng/vô hướng (`directed`), và danh sách các cạnh $(u, v, w)$.
**Đầu ra (Output):** Danh sách kề của từng đỉnh cùng thông tin đỉnh kề và trọng số.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Danh sách kề (Adjacency List):** Dùng `std::vector<std::vector<Edge>> adjList` kích thước $V$, trong đó `adjList[u]` lưu toàn bộ các cạnh xuất phát từ đỉnh `u` (tương ứng trực tiếp với `List<List<Edge>>` trong Java).
- **Cấu trúc `Edge`:** Gồm 2 trường `dest` (đỉnh đích) và `weight` (trọng số, mặc định là `1` nếu đồ thị không trọng số).
- So với ma trận kề tốn $O(V^2)$ bộ nhớ, danh sách kề chỉ tốn $O(V + E)$, rất hiệu quả cho đồ thị thưa và dễ duyệt các đỉnh kề của một đỉnh $u$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 — Khởi tạo:** Tạo lớp `Graph(n, isDirected)` khởi tạo `adjList` gồm `n` danh sách rỗng.
2. **Bước 2 — Thêm cạnh `addEdge(u, v, w)`:**
   - Kiểm tra tính hợp lệ của chỉ số đỉnh (`0 <= u, v < n`).
   - Thêm `Edge(v, w)` vào `adjList[u]`.
   - Nếu đồ thị vô hướng (`!directed`) và không phải cạnh khuyên (`u != v`), thêm tiếp `Edge(u, w)` vào `adjList[v]`.
3. **Bước 3 — Truy vấn & Biểu diễn:** Cung cấp các phương thức `getNeighbors(u)`, `countEdges()`, và `toString(showWeights)` để duyệt và in danh sách kề của đồ thị.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Khởi tạo đồ thị: $O(V)$.
  - Thêm một cạnh `addEdge`: $O(1)$ trung bình.
  - Duyệt toàn bộ danh sách kề (`toString` / `countEdges`): $O(V + E)$.
- **Độ phức tạp không gian:** $O(V + E)$ để lưu danh sách đỉnh và các cạnh (gấp đôi $E$ với đồ thị vô hướng).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị có hướng không trọng số | `n=6, directed=true`, các cạnh `(0,1),(1,2),(2,0),(2,1),(3,2),(4,5),(5,4)` | `0 -> [1]; 1 -> [2]; 2 -> [0, 1]; 3 -> [2]; 4 -> [5]; 5 -> [4]` |
| 2 | Đồ thị vô hướng có trọng số | `n=5, directed=false`, các cạnh `(0,1,6),(1,2,7),(2,0,5),(2,1,4),(3,4,10)` | `0 -> [(1, w=6), (2, w=5)]; 1 -> [(0, w=6), (2, w=7), (2, w=4)]; ...` (đối xứng 10 cạnh kề) |
| 3 | Trường hợp biên (đồ thị rỗng & 1 đỉnh có khuyên) | `emptyGraph(0)`, `singleGraph(1)` với cạnh `(0,0,3)` | `empty_n=0, single=0 -> [(0, w=3)]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

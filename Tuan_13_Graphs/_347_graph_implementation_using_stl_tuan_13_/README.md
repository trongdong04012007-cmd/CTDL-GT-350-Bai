# Bài 347: Graph Implementation using STL (Cài đặt đồ thị sử dụng thư viện STL)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_347_graph_implementation_using_stl_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Thiết kế và cài đặt cấu trúc dữ liệu Đồ thị tổng quát trong C++ sử dụng các container chuẩn của **STL** (`std::vector`, `std::pair`, `std::queue`), hỗ trợ cả đồ thị có hướng/vô hướng, có trọng số/không trọng số cùng các thao tác cơ bản: thêm cạnh, xóa cạnh, kiểm tra cạnh, lấy trọng số, duyệt BFS và DFS.

- **Đầu vào (Input):** Số đỉnh $V$, cờ `isDirected` và các thao tác `addEdge` / `removeEdge` / `bfs` / `dfs`.
- **Đầu ra (Output):** Kết quả các truy vấn cạnh và thứ tự đỉnh khi duyệt đồ thị theo BFS/DFS.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng **Danh sách kề (Adjacency List)** bằng `std::vector<std::vector<std::pair<int, int>>> adj`:
- `adj[u]` là một `std::vector` chứa các cặp `(v, weight)` biểu diễn các cạnh đi ra từ đỉnh `u`.
- So với ma trận kề, danh sách kề bằng `std::vector` giúp tiết kiệm bộ nhớ đáng kể ($O(V + E)$ thay vì $O(V^2)$) và tận dụng cơ chế tự động quản lý bộ nhớ của STL.
- Dùng `std::queue<int>` cho thuật toán tìm kiếm theo chiều rộng (BFS) và vector đánh dấu `std::vector<bool> visited` cho cả BFS và DFS.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Tạo lớp `STLGraph(V, isDirected)` cấp phát `adj` kích thước `V`.
2. **Bước 2 (Thêm & Xóa cạnh):**
   - `addEdge(u, v, weight)`: đẩy `(v, weight)` vào `adj[u]`; nếu đồ thị vô hướng và `u != v`, đẩy thêm `(u, weight)` vào `adj[v]`.
   - `removeEdge(u, v)`: tìm phần tử có đỉnh đích `v` trong `adj[u]` và xóa bằng `erase`; xử lý tương tự cho chiều ngược lại nếu là đồ thị vô hướng.
3. **Bước 3 (Duyệt BFS):** Đánh dấu `visited[start] = true`, đẩy `start` vào `std::queue<int>`. Lặp khi hàng đợi chưa rỗng: lấy đỉnh đầu `u`, ghi vào kết quả và đẩy các đỉnh kề chưa thăm vào hàng đợi.
4. **Bước 4 (Duyệt DFS):** Gọi đệ quy `dfsHelper(u)` để đánh dấu `visited[u] = true`, ghi `u` vào kết quả rồi lần lượt thăm sâu các đỉnh kề chưa thăm.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `addEdge`: $O(1)$ khấu hao.
  - `hasEdge` / `removeEdge`: $O(\deg(u))$.
  - `bfs` và `dfs`: $O(V + E)$ trên thành phần liên thông xuất phát từ `start`.
- **Độ phức tạp không gian:** $O(V + E)$ cho danh sách kề và mảng `visited`/hàng đợi.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị có hướng có trọng số | `V=6, E=5`: `(0,1,7), (0,2,3), (1,3,2), (2,4,5), (4,5,1)` | `BFS=[0,1,2,3,4,5]`, `DFS=[0,1,3,2,4,5]`, `w(0->2)=3` |
| 2 | Đồ thị vô hướng & xóa cạnh | `V=4`, cạnh `(0,1),(1,2),(2,3),(0,3)`, sau đó `removeEdge(0,3)` | `removed=true`, `hasEdge(0,3)=false`, `BFS=[0,1,2,3]` |
| 3 | Đồ thị không liên thông & 1 đỉnh | `V=5` gồm `{0,1}` và `{2,3,4}`; và `V=1` | `BFS(0)=[0,1]`, `BFS(2)=[2,3,4]`; `BFS(0)=[0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

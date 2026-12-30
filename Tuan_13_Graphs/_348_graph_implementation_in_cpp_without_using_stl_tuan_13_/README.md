# Bài 348: Graph Implementation in C++ without using STL (Cài đặt đồ thị trong C++ không dùng STL)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_348_graph_implementation_in_cpp_without_using_stl_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11, không dùng STL)

## 1. Mô tả bài toán
Cài đặt đầy đủ cấu trúc dữ liệu Đồ thị bằng ngôn ngữ C++ thuần mà **không sử dụng bất kỳ container nào của STL** (`std::vector`, `std::list`, `std::queue`, `std::stack`...). Hỗ trợ đồ thị có hướng/vô hướng, có trọng số, các thao tác thêm/xóa/kiểm tra cạnh và duyệt BFS/DFS.

- **Đầu vào (Input):** Số đỉnh $V$, cờ `isDirected`, các cạnh `(u, v, weight)` và đỉnh xuất phát duyệt đồ thị.
- **Đầu ra (Output):** Kết quả truy vấn cạnh và mảng thứ tự các đỉnh đã thăm trong BFS/DFS.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay cho `std::vector` và `std::queue`, chương trình tự quản lý bộ nhớ bằng con trỏ và mảng động:
- **Danh sách kề tự cài đặt:** Mỗi nút `AdjNode` chứa `dest`, `weight` và con trỏ `next`. Lớp `ManualGraph` giữ mảng con trỏ `AdjNode** head` kích thước $V$, trong đó `head[u]` là đầu danh sách liên kết đơn các đỉnh kề của `u`.
- **Hàng đợi thủ công cho BFS:** Dùng mảng động `queueArr` kích thước $V$ với hai chỉ số `front` và `rear`, đảm bảo mỗi đỉnh được đưa vào hàng đợi tối đa một lần.
- **Quản lý vòng đời bộ nhớ (RAII):** Destructor `~ManualGraph()` giải phóng toàn bộ các nút `AdjNode` trong từng danh sách liên kết và mảng `head`, đồng thời vô hiệu hóa copy constructor và toán tử gán để tránh lỗi giải phóng bộ nhớ hai lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Cấp phát mảng `head` gồm $V$ con trỏ `nullptr`.
2. **Bước 2 (Thêm cạnh `addEdge`):** Tạo `AdjNode(v, w, nullptr)` và nối vào cuối danh sách liên kết `head[u]` (giữ thứ tự duyệt theo thứ tự thêm cạnh). Nếu đồ thị vô hướng và `u != v`, thêm nút đối xứng vào `head[v]`.
3. **Bước 3 (Xóa cạnh `removeEdge`):** Duyệt danh sách `head[u]` bằng hai con trỏ `prev` và `curr`. Khi tìm thấy `curr->dest == v`, cập nhật liên kết bỏ qua `curr` rồi `delete curr`.
4. **Bước 4 (Duyệt BFS & DFS):** Cấp phát mảng `bool* visited` kích thước $V$. BFS sử dụng mảng `queueArr` với `front`/`rear`; DFS dùng hàm đệ quy `dfsHelper`. Giải phóng các mảng tạm trước khi trả về số lượng đỉnh đã duyệt.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `addEdge` (chèn cuối danh sách): $O(\deg(u))$.
  - `removeEdge` / `hasEdge`: $O(\deg(u))$.
  - `bfs` và `dfs`: $O(V + E)$.
- **Độ phức tạp không gian:** $O(V + E)$ cho mảng con trỏ `head` và tối đa $2E$ nút `AdjNode`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị có hướng có trọng số | `V=5`: `(0,1,10), (0,2,20), (1,3,-5), (2,4,15)` | `BFS=[0,1,2,3,4]`, `DFS=[0,1,3,2,4]`, `w(1->3)=-5` |
| 2 | Đồ thị vô hướng & xóa cạnh `(1,2)` | `V=4`, cạnh `(0,1),(1,2),(2,3),(0,3)` | `removed=true`, `hasEdge(1,2)=false`, `BFS=[0,1,3,2]` |
| 3 | Trường hợp biên: 1 đỉnh & rỗng | `V=1` và `V=0` | `BFS=[0]` với `V=1`; `len=0` với `V=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

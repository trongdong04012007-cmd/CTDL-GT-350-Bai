# Bài 349: Implement Graph Data Structure in C (Cài đặt cấu trúc dữ liệu đồ thị theo phong cách C)

- **Tuần:** Tuần 13 — Graphs
- **Thư mục:** `_349_implement_graph_data_structure_in_c_tuan_13_`
- **Ngôn ngữ:** C++ (chuẩn C++11, mô phỏng cài đặt thuần C)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu Đồ thị theo phong cách ngôn ngữ C truyền thống (sử dụng `struct`, con trỏ thuần và cấp phát bộ nhớ động `malloc` / `calloc` / `free`), hỗ trợ đồ thị có hướng/vô hướng, có trọng số, các hàm tạo/hủy đồ thị, thêm/xóa cạnh, kiểm tra cạnh và duyệt BFS/DFS.

> **Lưu ý:** Đề bài gốc yêu cầu cài đặt bằng C; để đồng bộ biên dịch toàn bộ dự án bằng `g++ -std=c++11 -O2 -Wall`, mã nguồn `main.cpp` được viết theo chuẩn **C++11 tương đương** giữ nguyên toàn bộ cấu trúc `struct` và quản lý bộ nhớ `std::malloc` / `std::free` đặc trưng của C.

- **Đầu vào (Input):** Số đỉnh $V$, cờ `directed` và tập các cạnh `(src, dest, weight)`.
- **Đầu ra (Output):** Cấu trúc `Graph` hoạt động chính xác với các hàm `addEdge`, `removeEdge`, `hasEdge`, `bfsGraph`, `dfsGraph`, `destroyGraph`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Cấu trúc đồ thị gồm 3 `struct` lồng nhau:
- `AdjListNode`: một nút trong danh sách kề gồm `dest`, `weight`, và con trỏ `next`.
- `AdjList`: quản lý một danh sách kề của một đỉnh gồm hai con trỏ `head` và `tail` (giúp thao tác chèn cuối danh sách đạt $O(1)$).
- `Graph`: chứa số đỉnh `V`, cờ `directed`, và mảng động `array` gồm `V` phần tử kiểu `AdjList`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (`createGraph`):** Cấp phát `struct Graph` bằng `std::malloc`, sau đó cấp phát mảng `V` phần tử `AdjList` và gán `head = tail = NULL` cho từng đỉnh.
2. **Bước 2 (`addEdge`):** Tạo `AdjListNode` mới và nối vào `tail` của `graph->array[src]` trong $O(1)$. Nếu `!graph->directed` và `src != dest`, nối thêm chiều ngược lại vào `graph->array[dest]`.
3. **Bước 3 (`removeEdge` & `hasEdge`):** Duyệt danh sách liên kết từ `head` của đỉnh nguồn để kiểm tra tồn tại cạnh hoặc gỡ nút khớp `dest` (cập nhật lại `head`/`tail` và gọi `std::free`).
4. **Bước 4 (`bfsGraph` & `dfsGraph`):** Cấp phát mảng `visited` bằng `std::calloc` (tự khởi tạo về `0`) và hàng đợi mảng `queueArr` bằng `std::malloc`, thực hiện duyệt rồi giải phóng bộ nhớ tạm.
5. **Bước 5 (`destroyGraph`):** Duyệt toàn bộ $V$ danh sách kề để `std::free` từng `AdjListNode`, sau đó `std::free(graph->array)` và `std::free(graph)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `createGraph`: $O(V)$.
  - `addEdge`: $O(1)$ nhờ lưu con trỏ `tail`.
  - `hasEdge` / `removeEdge`: $O(\deg(u))$.
  - `bfsGraph` / `dfsGraph` / `destroyGraph`: $O(V + E)$.
- **Độ phức tạp không gian:** $O(V + E)$ cho mảng `AdjList` và các nút danh sách kề.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị vô hướng 5 đỉnh | `V=5`, 7 cạnh `(0,1),(0,4),(1,2),(1,3),(1,4),(2,3),(3,4)` | `BFS=[0,1,4,2,3]`, `DFS=[0,1,2,3,4]` |
| 2 | Đồ thị có hướng có trọng số & xóa cạnh | `V=4`, các cạnh `(0,1,4),(0,2,8),(1,3,6),(2,3,-2)`, xóa `(0,1)` | `removed=1`, `hasEdge(0,1)=0`, `BFS=[0,2,3]` |
| 3 | Trường hợp biên: 1 đỉnh & rỗng | `V=1` và `V=0` | `BFS=[0]` với `V=1`; `len=0` với `V=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 181: Depth First Search (DFS) | Iterative & Recursive Implementation (Tìm kiếm theo chiều sâu | Đệ quy & Không đệ quy)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Graphs, Stack)
- **Thư mục:** `_181_depth_first_search_dfs_iterative_recursive_implementati_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị gồm $n$ đỉnh đánh số từ $0$ đến $n - 1$, biểu diễn bằng danh sách kề `adj`, và một đỉnh xuất phát `start`. Hãy thực hiện thuật toán **Tìm kiếm theo chiều sâu (Depth First Search - DFS)** để duyệt qua toàn bộ các đỉnh của đồ thị (bao gồm cả trường hợp đồ thị không liên thông) bằng cả hai phương pháp: **đệ quy** và **không đệ quy dùng Stack**.
- **Đầu vào (Input):** Số đỉnh `n`, danh sách kề `std::vector<std::vector<int>> adj`, đỉnh bắt đầu `start`.
- **Đầu ra (Output):** Mảng `std::vector<int>` ghi lại thứ tự các đỉnh được thăm.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Biểu diễn đồ thị:** Dùng danh sách kề `std::vector<std::vector<int>> adj` và mảng đánh dấu `std::vector<bool> visited(n, false)` để tránh lặp vô hạn khi đồ thị có chu trình hoặc cạnh khuyên.
- **DFS đệ quy:** Đánh dấu `visited[u] = true`, ghi nhận `u`, sau đó duyệt tuần tự các đỉnh kề `v` chưa thăm theo thứ tự trong `adj[u]`.
- **DFS không đệ quy dùng `std::stack<int>`:**
  - Để thứ tự duyệt khớp **hoàn toàn** với DFS đệ quy, ta **chỉ đánh dấu `visited[u] = true` khi lấy `u` ra khỏi stack** (không đánh dấu lúc đẩy vào).
  - Nếu `u` đã được thăm trước đó thì bỏ qua (`continue`).
  - Khi đẩy các đỉnh kề `v` của `u` vào stack, ta duyệt **ngược chiều** từ cuối mảng `adj[u]` về đầu để đỉnh kề đầu tiên nằm trên đỉnh stack và được lấy ra trước (LIFO).
- Ngoài ra, vòng lặp kiểm tra mọi đỉnh `0..n-1` đảm bảo không bỏ sót các thành phần liên thông khác.

## 3. Các bước thực hiện giải thuật
**Phương pháp không đệ quy (`dfsIterativeAll`):**
1. Nếu `n <= 0`, trả về mảng rỗng. Khởi tạo `visited` gồm `n` phần tử `false`.
2. Bắt đầu từ `start` (và sau đó lặp `i` từ `0` đến `n - 1` nếu `!visited[i]`):
   - Đẩy đỉnh nguồn vào `std::stack<int> st`.
   - Trong khi `st` chưa rỗng:
     - Lấy `u = st.top()`, xóa khỏi `st`.
     - Nếu `visited[u]` đã là `true`, bỏ qua sang vòng lặp kế tiếp.
     - Đánh dấu `visited[u] = true` và thêm `u` vào `order`.
     - Duyệt `i` từ `adj[u].size() - 1` về `0`: nếu `!visited[adj[u][i]]`, đẩy `adj[u][i]` vào `st`.
3. Trả về `order`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(V + E)$ với $V = n$ là số đỉnh và $E$ là tổng số cạnh, vì mỗi đỉnh và mỗi cạnh được xét một số lần hằng số.
- **Độ phức tạp không gian:** $O(V)$ cho mảng `visited` và Call Stack đệ quy (hoặc $O(V + E)$ trong trường hợp xấu nhất cho `std::stack` ở bản lặp nếu một đỉnh đẩy nhiều bản sao đỉnh kề trước khi được thăm).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị vô hướng liên thông có chu trình | `n = 6`, cạnh `(0-1,0-2,1-3,1-4,2-4,3-5,4-5)`, `start = 0` | `[0, 1, 3, 5, 4, 2]` |
| 2 | Đồ thị rỗng & đồ thị 1 đỉnh có cạnh khuyên | `n = 0` và `n = 1` (`0->0`) | `[]` và `[0]` |
| 3 | Đồ thị không liên thông gồm 3 thành phần | `n = 6`, `{0-1-2}, {3-4}, {5}`, `start = 0` | `[0, 1, 2, 3, 4, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 202: Check if an undirected graph contains cycle or not (Kiểm tra đồ thị vô hướng có chứa chu trình hay không)

- **Tuần:** Tuần 6 — Queue (Graphs, Queue)
- **Thư mục:** `_202_check_if_an_undirected_graph_contains_cycle_or_not_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị vô hướng gồm `n` đỉnh (đánh số từ `0` đến `n - 1`) biểu diễn bằng danh sách kề `adj`. Hãy xác định xem đồ thị có tồn tại ít nhất một **chu trình (cycle)** hay không.

- **Đầu vào (Input):** Số đỉnh `n` và danh sách kề `adj` của đồ thị vô hướng (có thể không liên thông).
- **Đầu ra (Output):** `true` nếu đồ thị có chu trình, ngược lại trả về `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Khi duyệt một đồ thị vô hướng bằng **BFS**, ta tạo ra một cây khung cho mỗi thành phần liên thông.
- Với mỗi đỉnh `u` đang xét và một đỉnh kề `v` của nó:
  - Nếu `v` chưa được thăm (`!visited[v]`): ta đánh dấu đã thăm và đưa `(v, u)` vào hàng đợi (`u` là cha trực tiếp của `v`).
  - Nếu `v` đã được thăm (`visited[v] == true`) và `v != parent`: chứng tỏ có một cạnh nối tới đỉnh đã xuất hiện trước đó không phải cạnh vừa đi tới `u` — tức là **tồn tại chu trình** (kể cả trường hợp tự khuyên `u == v`).
- **Cấu trúc dữ liệu:**
  - `std::queue<std::pair<int, int>>`: lưu cặp `(đỉnh, đỉnh cha)`.
  - `std::vector<bool> visited`: đánh dấu các đỉnh đã đi qua.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `n <= 0`, trả về `false`. Khởi tạo mảng `visited` kích thước `n` với giá trị `false`.
2. **Bước 2:** Duyệt `start` từ `0` đến `n - 1`. Nếu `visited[start] == true`, bỏ qua.
3. **Bước 3:** Tạo hàng đợi `q`, đánh dấu `visited[start] = true`, đưa `(start, -1)` vào `q`.
4. **Bước 4:** Khi `q` chưa rỗng:
   - Lấy cặp `(u, parent)` ở đầu `q` và pop ra.
   - Duyệt từng đỉnh kề `v` trong `adj[u]`:
     - Nếu `!visited[v]`: đánh dấu `visited[v] = true` và đẩy `(v, u)` vào `q`.
     - Ngược lại, nếu `v != parent`: trả về `true` ngay lập tức.
5. **Bước 5:** Nếu duyệt hết toàn bộ thành phần liên thông mà không phát hiện chu trình, trả về `false`.

## 4. Phân tích độ phức tạp
Gọi `V` là số đỉnh và `E` là số cạnh của đồ thị:
- **Độ phức tạp thời gian:** $O(V + E)$. Mỗi đỉnh được thăm đúng 1 lần và mỗi cạnh được kiểm tra tối đa 2 lần trong danh sách kề. Nếu phát hiện chu trình sớm, thuật toán dừng ngay.
- **Độ phức tạp không gian:** $O(V)$ cho mảng `visited` và hàng đợi `q`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị không liên thông có chu trình ở thành phần thứ 2 | `n = 7`, TP1: cây `0-1-2`, TP2: chu trình `3-4-5-6-3` | `true` |
| 2 | Rừng (Forest) gồm 2 cây rời nhau, không có chu trình | `n = 6`, các cạnh `0-1, 0-2, 3-4, 4-5` | `false` |
| 3 | Trường hợp biên: đồ thị rỗng, 1 đỉnh không cạnh, 1 đỉnh có self-loop | `n = 0`; `n = 1` (rỗng); `n = 1` (cạnh `0-0`) | `empty: false`, `single: false`, `selfLoop: true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

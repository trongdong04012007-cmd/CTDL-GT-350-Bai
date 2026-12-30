# Bài 200: Breadth First Search (BFS) | Iterative & Recursive Implementation (Tìm kiếm theo chiều rộng - Cài đặt Lặp & Đệ quy)

- **Tuần:** Tuần 6 — Queue (Graphs, Queue)
- **Thư mục:** `_200_breadth_first_search_bfs_iterative_recursive_implementa_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị gồm `n` đỉnh (đánh số từ `0` đến `n - 1`) được biểu diễn bằng danh sách kề `adj`. Yêu cầu cài đặt thuật toán **Tìm kiếm theo chiều rộng (Breadth-First Search - BFS)** theo cả hai phương pháp:
1. **Lặp (Iterative):** sử dụng vòng lặp kết hợp hàng đợi (`std::queue`).
2. **Đệ quy (Recursive):** sử dụng hàm đệ quy kết hợp hàng đợi (`std::queue`).

- **Đầu vào (Input):** Số nguyên `n` là số đỉnh và danh sách kề `adj`. Đồ thị có thể liên thông hoặc không liên thông, có thể chứa chu trình hoặc tự khuyên (self-loop).
- **Đầu ra (Output):** Mảng thứ tự các đỉnh được duyệt theo đúng trình tự BFS cho cả hai cách cài đặt.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **BFS** duyệt đồ thị theo từng lớp (level-order): từ một đỉnh bắt đầu, thăm toàn bộ các đỉnh kề trực tiếp với nó (khoảng cách 1), rồi mới tới các đỉnh ở khoảng cách 2, v.v.
- **Cấu trúc dữ liệu chính:**
  - `std::queue<int>`: lưu trữ các đỉnh đã phát hiện nhưng chưa mở rộng các đỉnh kề (theo nguyên tắc FIFO).
  - `std::vector<bool> visited`: đánh dấu các đỉnh đã được đưa vào hàng đợi để tránh thăm lặp lại hoặc kẹt trong chu trình.
- Để xử lý đồ thị **không liên thông**, ta lặp qua tất cả các đỉnh `start` từ `0` đến `n - 1`; nếu `start` chưa được thăm thì khởi chạy BFS từ `start`.
- Trong phiên bản **đệ quy**, mỗi lời gọi đệ quy lấy 1 đỉnh ở đầu hàng đợi, đẩy các đỉnh kề chưa thăm vào cuối hàng đợi, rồi gọi đệ quy xử lý phần còn lại của hàng đợi cho tới khi hàng đợi rỗng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `n <= 0` thì trả về danh sách rỗng. Khởi tạo mảng `visited` kích thước `n` với giá trị `false`, một hàng đợi `q` và mảng kết quả `order`.
2. **Bước 2:** Duyệt biến `start` từ `0` đến `n - 1`. Nếu `visited[start] == true`, bỏ qua sang đỉnh tiếp theo.
3. **Bước 3:** Đánh dấu `visited[start] = true` và đưa `start` vào hàng đợi `q`.
4. **Bước 4:**
   - **Cách lặp:** Khi `q` chưa rỗng, lấy đỉnh `u = q.front()`, pop khỏi `q` và thêm `u` vào `order`. Duyệt mọi đỉnh kề `v` của `u`: nếu `v` hợp lệ và `!visited[v]`, đánh dấu `visited[v] = true` và push `v` vào `q`.
   - **Cách đệ quy:** Gọi hàm `bfsRecursiveHelper(adj, q, visited, order)` thực hiện đúng 1 lần pop đỉnh `u`, đưa các đỉnh kề chưa thăm vào `q`, sau đó gọi lại chính nó nếu `q` chưa rỗng.
5. **Bước 5:** Lặp lại cho hết mọi thành phần liên thông rồi trả về `order`.

## 4. Phân tích độ phức tạp
Gọi `V` là số đỉnh (`n`) và `E` là số cạnh của đồ thị:
- **Độ phức tạp thời gian:** $O(V + E)$. Mỗi đỉnh được đưa vào hàng đợi và lấy ra đúng 1 lần ($O(V)$), mỗi cạnh trong danh sách kề được xét tối đa 1 lần (với đồ thị có hướng) hoặc 2 lần (với đồ thị vô hướng) ($O(E)$).
- **Độ phức tạp không gian:** $O(V)$. Mảng `visited`, mảng `order`, hàng đợi `q` (và ngăn xếp lời gọi đệ quy trong phiên bản đệ quy) đều tiêu tốn tối đa $O(V)$ bộ nhớ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị liên thông dạng cây 7 đỉnh (`0..6`) | `n = 7`, cạnh `0-1, 0-2, 1-3, 1-4, 2-5, 2-6` | `[0, 1, 2, 3, 4, 5, 6]` (cả Iterative & Recursive) |
| 2 | Đồ thị không liên thông có chu trình, self-loop và đỉnh cô lập | `n = 6`, TP1: `0-1-2-0` + self-loop `1-1`, TP2: `3`, TP3: `4-5` | `[0, 1, 2, 3, 4, 5]` (cả Iterative & Recursive) |
| 3 | Trường hợp biên: đồ thị rỗng và đồ thị 1 đỉnh | `n = 0` và `n = 1` (không có cạnh) | `n = 0 -> []`, `n = 1 -> [0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

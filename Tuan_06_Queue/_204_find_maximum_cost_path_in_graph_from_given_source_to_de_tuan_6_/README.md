# Bài 204: Find maximum cost path in graph from given source to destination (Tìm đường đi có chi phí lớn nhất từ nguồn đến đích trong đồ thị)

- **Tuần:** Tuần 6 — Queue (Graphs, Queue)
- **Thư mục:** `_204_find_maximum_cost_path_in_graph_from_given_source_to_de_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một đồ thị có trọng số gồm `n` đỉnh (đánh số từ `0` đến `n - 1`), các cạnh có thể mang trọng số dương, `0` hoặc âm, và đồ thị có thể chứa chu trình. Hãy tìm tổng trọng số **lớn nhất** của một **đường đi đơn** (simple path — không đi qua đỉnh nào quá một lần) từ đỉnh xuất phát `src` đến đỉnh đích `dest`.

- **Đầu vào (Input):** Số đỉnh `n`, danh sách kề có trọng số `adj`, đỉnh nguồn `src`, đỉnh đích `dest`.
- **Đầu ra (Output):** Cặp giá trị `(found, maxCost)` cho biết có tồn tại đường đi từ `src` đến `dest` hay không và chi phí lớn nhất đạt được.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Vì đồ thị có thể chứa chu trình (thậm chí chu trình dương hoặc cạnh âm), nếu cho phép lặp đỉnh thì chi phí có thể tăng vô hạn. Do đó, điều kiện đường đi đơn yêu cầu mỗi trạng thái đường đi phải ghi nhớ tập các đỉnh đã đi qua trên nhánh hiện tại.
- Ta sử dụng **BFS theo không gian trạng thái**: mỗi phần tử trong hàng đợi (`PathState`) lưu:
  - `node`: đỉnh hiện tại đang đứng.
  - `cost`: tổng chi phí tích lũy từ `src` tới `node`.
  - `visited`: mảng `std::vector<bool>` đánh dấu các đỉnh đã xuất hiện trên đường đi hiện tại.
- Khi lấy một trạng thái có `node == dest`, ta cập nhật `maxCost`. Lưu ý không mở rộng tiếp từ `dest` vì bất kỳ đường đi đơn nào cũng chỉ đi qua `dest` tối đa 1 lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra tính hợp lệ của `n`, `src`, `dest`. Nếu không hợp lệ, trả về `(false, 0)`.
2. **Bước 2:** Khởi tạo `found = false`, `maxCost = LLONG_MIN` và hàng đợi `q`. Tạo trạng thái ban đầu `{src, 0, visited}` với `visited[src] = true`, đẩy vào `q`.
3. **Bước 3:** Khi `q` chưa rỗng:
   - Lấy trạng thái `cur` ở đầu hàng đợi.
   - Nếu `cur.node == dest`: cập nhật `maxCost = max(maxCost, cur.cost)`, đặt `found = true` và `continue`.
   - Duyệt từng cạnh kề `e` xuất phát từ `cur.node`: nếu `!cur.visited[e.to]`, tạo trạng thái mới `nextState` với `node = e.to`, `cost = cur.cost + e.weight`, sao chép `visited` và đánh dấu `nextState.visited[e.to] = true`, rồi đẩy vào `q`.
4. **Bước 4:** Khi hàng đợi rỗng, trả về `(found, found ? maxCost : 0)`.

## 4. Phân tích độ phức tạp
Gọi `V` là số đỉnh của đồ thị:
- **Độ phức tạp thời gian:** $O(V! \cdot V)$ trong trường hợp xấu nhất (đồ thị đầy đủ), vì thuật toán cần xét tất cả các đường đi đơn từ `src` đến `dest` (bài toán đường đi đơn dài nhất là NP-hard trên đồ thị tổng quát). Mỗi lần mở rộng sao chép mảng `visited` tốn $O(V)$.
- **Độ phức tạp không gian:** $O(\text{số trạng thái trong queue} \times V)$, trường hợp xấu nhất tỉ lệ với $O(V! \cdot V)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đồ thị vô hướng có chu trình, trọng số dương | `n = 5`, các cạnh `(0,1,10), (0,2,3), (1,2,4), (1,3,5), (2,3,8), (2,4,2), (3,4,6)`, `0 -> 4` | `found = true, maxCost = 28` (`0->1->2->3->4`) |
| 2 | Đồ thị có trọng số âm (cả trường hợp kết quả dương và âm) | G1: `n=4`, `(0,1,-2), (0,2,4), (1,2,10), (1,3,5), (2,3,-1)`, `0 -> 3`; G2: `n=3`, `(0,1,-5), (1,2,-3)`, `0 -> 2` | `G1: (true, 19)`, `G2: (true, -8)` |
| 3 | Đích không tới được và nguồn trùng đích | `n = 4`, cạnh `(0,1,7), (2,3,9)`: `0 -> 3` và `0 -> 0` | `0->3: found = false`; `0->0: (true, 0)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

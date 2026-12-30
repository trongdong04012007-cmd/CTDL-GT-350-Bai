# Bài 300: Find all nodes at given distance from leaf nodes in a binary tree (Tìm tất cả các nút cách nút lá một khoảng cho trước trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_300_find_all_nodes_at_given_distance_from_leaf_nodes_in_a_b_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân và một số nguyên không âm $k$. Hãy tìm tất cả các nút phân biệt trong cây sao cho nút đó là tổ tiên nằm cách ít nhất một nút lá đúng $k$ cạnh. Mỗi nút thỏa mãn chỉ được liệt kê **đúng một lần** (tránh trùng lặp khi một nút có nhiều nút lá cùng cách $k$ cạnh).

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân và khoảng cách $k$.  
**Đầu ra (Output):** Danh sách giá trị các nút cách nút lá đúng $k$ cạnh (không trùng lặp).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:**
  - Mảng `path` (`std::vector<const Node*>`) lưu đường đi từ gốc tới nút đang xét trong DFS.
  - Mảng `visited` (`std::vector<bool>`) song song với `path` để đánh dấu xem nút ở độ sâu tương ứng trên đường đi hiện tại đã được đưa vào kết quả hay chưa.
- **Ý tưởng giải thuật:**
  - Khi DFS đi tới một nút lá (cả `left` và `right` đều `nullptr`), toàn bộ đường đi từ gốc tới lá đang nằm trong `path`.
  - Tổ tiên cách nút lá này đúng $k$ cạnh nằm tại chỉ số `idx = path.size() - 1 - k`.
  - Nếu `idx >= 0` và `!visited[idx]`, ta thêm `path[idx]->val` vào kết quả và đánh dấu `visited[idx] = true`. Vì một nút tổ tiên chỉ bị pop khỏi `path` sau khi toàn bộ cây con của nó đã duyệt xong, cờ `visited[idx]` đảm bảo nút đó không bao giờ bị ghi nhận hai lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr` hoặc `k < 0`, trả về danh sách rỗng.
2. **Bước 2:** Trong hàm DFS tại `node`: đẩy `node` vào `path` và `false` vào `visited`.
3. **Bước 3:** Kiểm tra nếu `node` là nút lá (`!node->left && !node->right`):
   - Tính `idx = (int)path.size() - 1 - k`.
   - Nếu `idx >= 0` và `!visited[idx]`, thêm `path[idx]->val` vào `result` và gán `visited[idx] = true`.
4. **Bước 4:** Nếu `node` không phải lá, gọi đệ quy xuống `node->left` và `node->right`.
5. **Bước 5:** Trước khi quay lui, pop phần tử cuối khỏi `path` và `visited`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút của cây, vì mỗi nút được thăm một lần và việc truy cập chỉ số `idx` trong `path` tốn $\mathcal{O}(1)$.
- **Độ phức tạp không gian:** $\mathcal{O}(h)$ với $h$ là chiều cao cây cho hai vector `path`, `visited` và ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây tổng quát có lá ở nhiều độ sâu | Cây `[1..8]`, `k = 1` và `k = 2` | `k=1`: `[2, 6, 3]`; `k=2`: `[1, 3]` |
| 2 | Cây rỗng, `k = 0`, `k` quá lớn | Cây rỗng và `[10, 20, 30, 40]` với `k = 0`, `k = 5` | `k=0`: `[40, 30]`; `k=5`: `[]` |
| 3 | Cây 1 nút và cây lệch 1 nhánh | `[-7]` (`k=0,1`) và chuỗi `1->2->3->4` (`k=2`) | `[-7]` với `k=0`; `[2]` với `k=2` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

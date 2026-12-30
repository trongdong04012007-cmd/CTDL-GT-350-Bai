# Bài 191: Level Order Traversal of Binary Tree (Duyệt cây nhị phân theo mức)

- **Tuần:** Tuần 6 — Binary Tree, Queue
- **Thư mục:** `_191_level_order_traversal_of_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân với con trỏ gốc `root`. Yêu cầu duyệt tất cả các nút của cây theo từng mức (từ tầng trên xuống tầng dưới, và từ trái sang phải trong cùng một tầng — còn gọi là duyệt theo chiều rộng BFS).

- **Input:** Con trỏ gốc `root` của cây nhị phân.
- **Output:** Mảng `std::vector<int>` chứa giá trị các nút theo đúng thứ tự Level Order.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để duyệt các nút theo đúng thứ tự tầng từ trên xuống và từ trái sang phải, ta sử dụng **Hàng đợi (Queue - `std::queue<const Node*>`)** theo cơ chế **FIFO**:
- Nút được thăm trước sẽ đưa các con của nó (con trái trước, con phải sau) vào cuối hàng đợi.
- Nhờ vậy, tất cả các nút ở tầng $k$ đều được lấy ra xử lý hết trước khi đến bất kỳ nút nào ở tầng $k + 1$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo mảng `result`. Nếu `root == nullptr`, trả về `result` rỗng.
2. **Bước 2:** Khởi tạo hàng đợi `q` và đẩy `root` vào `q`.
3. **Bước 3:** Lặp khi `q` chưa rỗng:
   - Lấy nút đầu hàng đợi `curr = q.front()` và xóa khỏi hàng đợi (`q.pop()`).
   - Thêm `curr->data` vào `result`.
   - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `q`.
   - Nếu `curr->right != nullptr`, đẩy `curr->right` vào `q`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của cây, vì mỗi nút được đưa vào và lấy ra khỏi hàng đợi đúng một lần.
- **Độ phức tạp không gian:** $O(n)$ (chính xác hơn là $O(w)$ với $w$ là bề rộng lớn nhất của cây, đạt tối đa $\lceil n/2 \rceil$ ở tầng lá của cây nhị phân đầy đủ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 7 nút | `[15, 10, 20, 8, 12, 16, 25]` | `[15, 10, 20, 8, 12, 16, 25]` |
| 2 | Cây không đầy đủ | Gốc `1`, con `(2, 3)`, lá phải `4` (của 2), `5` (của 3) | `[1, 2, 3, 4, 5]` |
| 3 | Cây rỗng | `nullptr` | `[]` |
| 4 | Cây có 1 nút âm | `[-7]` | `[-7]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 177: Postorder Tree Traversal | Iterative & Recursive (Duyệt cây theo thứ tự sau | Đệ quy & Không đệ quy)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Binary Tree, Stack)
- **Thư mục:** `_177_postorder_tree_traversal_iterative_recursive_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân gốc `root`. Hãy duyệt toàn bộ cây theo **thứ tự sau (Postorder Traversal)**: thăm **Cây con trái (Left) -> Cây con phải (Right) -> Nút gốc (Root)**.
- **Đầu vào (Input):** Con trỏ gốc `TreeNode* root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa giá trị các nút theo thứ tự Postorder, cài đặt bằng cả hai cách: **đệ quy (Recursive)** và **không đệ quy dùng Stack (Iterative)**.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phương pháp đệ quy:** Thăm đệ quy nhánh trái, tiếp theo là nhánh phải, cuối cùng mới ghi nhận giá trị nút hiện tại.
- **Phương pháp không đệ quy (Iterative):** Sử dụng một `std::stack<TreeNode*>` kết hợp con trỏ `curr` và biến `lastVisited` để theo dõi nút vừa được xử lý gần nhất:
  - Liên tục đi xuống nhánh trái và đẩy các nút vào stack cho đến khi `curr == nullptr`.
  - Xem nút trên đỉnh stack (`peekNode = st.top()`). Nếu nút này có nhánh phải và nhánh phải đó **chưa được thăm** (`lastVisited != peekNode->right`), ta chuyển `curr = peekNode->right` để duyệt nhánh phải trước.
  - Ngược lại (không có nhánh phải hoặc nhánh phải vừa thăm xong), ta ghi nhận `peekNode->val`, cập nhật `lastVisited = peekNode` và lấy `peekNode` khỏi stack.

## 3. Các bước thực hiện giải thuật
**Phương pháp dùng 1 Stack (`postorderIterative`):**
1. Khởi tạo `st` rỗng, `curr = root`, `lastVisited = nullptr`.
2. Lặp khi `curr != nullptr` hoặc `!st.empty()`:
   - Nếu `curr != nullptr`: đẩy `curr` vào `st`, gán `curr = curr->left`.
   - Ngược lại (`curr == nullptr`):
     - Lấy `peekNode = st.top()`.
     - Nếu `peekNode->right != nullptr` và `lastVisited != peekNode->right`, gán `curr = peekNode->right`.
     - Ngược lại: thêm `peekNode->val` vào kết quả, gán `lastVisited = peekNode`, gọi `st.pop()`.
3. Trả về mảng kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút được đẩy vào và lấy ra khỏi stack tối đa 1 lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây ($O(\log N)$ cho cây cân bằng và $O(N)$ cho cây suy biến). Việc dùng 1 stack giúp tiết kiệm bộ nhớ hơn so với giải thuật dùng 2 stack hoặc lưu mảng đảo ngược.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân tổng quát | `[1, 2, 3, 4, null, 5, 6, null, null, 7, 8]` | `[4, 2, 7, 8, 5, 6, 3, 1]` |
| 2 | Cây rỗng và cây 1 nút (trường hợp biên) | `[]` và `[99]` | `[]` và `[99]` |
| 3 | Cây lệch zig-zag có số âm và trùng lặp | `-5 -> L:-5 -> R:0 -> L:10` | `[10, 0, -5, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

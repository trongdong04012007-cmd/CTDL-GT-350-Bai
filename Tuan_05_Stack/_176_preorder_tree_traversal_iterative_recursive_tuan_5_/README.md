# Bài 176: Preorder Tree Traversal | Iterative & Recursive (Duyệt cây theo thứ tự trước | Đệ quy & Không đệ quy)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Binary Tree, Stack)
- **Thư mục:** `_176_preorder_tree_traversal_iterative_recursive_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân gốc `root`. Hãy duyệt tất cả các nút trong cây theo **thứ tự trước (Preorder Traversal)**: thăm **Nút gốc (Root) -> Cây con trái (Left) -> Cây con phải (Right)**.
- **Đầu vào (Input):** Con trỏ gốc `TreeNode* root` của cây nhị phân (mỗi nút chứa giá trị nguyên `val`, con trỏ `left`, `right`).
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa danh sách giá trị các nút theo thứ tự duyệt Preorder, cài đặt bằng cả hai phương pháp: **đệ quy (Recursive)** và **không đệ quy dùng Stack (Iterative)**.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phương pháp đệ quy:** Dựa trực tiếp vào định nghĩa Preorder: ghi nhận giá trị của nút hiện tại, sau đó gọi đệ quy cho nhánh trái rồi nhánh phải. Hệ thống dùng Call Stack để lưu trạng thái quay lui.
- **Phương pháp không đệ quy (Iterative):** Mô phỏng Call Stack bằng cấu trúc dữ liệu `std::stack<TreeNode*>`. Do ngăn xếp hoạt động theo nguyên tắc **LIFO (Last-In, First-Out)**, khi lấy một nút ra khỏi stack để thăm, ta phải đẩy **con phải (`right`) vào trước**, rồi mới đẩy **con trái (`left`) vào sau** để đảm bảo nhánh trái luôn được xử lý trước nhánh phải.

## 3. Các bước thực hiện giải thuật
**Phương pháp đệ quy (`preorderRecursive`):**
1. Nếu `root == nullptr`, dừng và quay về.
2. Thêm `root->val` vào mảng kết quả.
3. Gọi đệ quy cho `root->left`, sau đó gọi đệ quy cho `root->right`.

**Phương pháp dùng Stack (`preorderIterative`):**
1. Nếu `root == nullptr`, trả về mảng rỗng.
2. Khởi tạo `std::stack<TreeNode*> st` và đẩy `root` vào `st`.
3. Lặp khi `st` chưa rỗng:
   - Lấy nút trên đỉnh `curr = st.top()`, xóa khỏi `st`.
   - Thêm `curr->val` vào kết quả.
   - Nếu `curr->right != nullptr`, đẩy `curr->right` vào `st`.
   - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `st`.
4. Trả về mảng kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số lượng nút của cây, vì mỗi nút đều được đẩy vào/lấy ra khỏi stack (hoặc lời gọi hàm) đúng 1 lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao của cây (trường hợp tốt nhất cây cân bằng là $O(\log N)$, trường hợp xấu nhất cây suy biến lệch hẳn một phía là $O(N)$) cho không gian ngăn xếp.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân tổng quát | `[1, 2, 3, 4, null, 5, 6, null, null, 7, 8]` | `[1, 2, 4, 3, 5, 7, 8, 6]` |
| 2 | Cây rỗng và cây 1 nút (trường hợp biên) | `[]` và `[42]` | `[]` và `[42]` |
| 3 | Cây lệch có giá trị âm và trùng lặp | `-10 -> R:5 -> L:-3 -> R:5` | `[-10, 5, -3, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

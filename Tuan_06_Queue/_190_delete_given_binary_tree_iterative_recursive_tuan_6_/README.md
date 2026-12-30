# Bài 190: Delete given Binary Tree | Iterative & Recursive (Xóa toàn bộ cây nhị phân bằng lặp và đệ quy)

- **Tuần:** Tuần 6 — Binary Tree, Queue
- **Thư mục:** `_190_delete_given_binary_tree_iterative_recursive_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân được cấp phát động với con trỏ gốc `root`. Yêu cầu giải phóng toàn bộ bộ nhớ của các nút trong cây và đặt `root = nullptr` (tránh lỗi con trỏ treo - dangling pointer) theo cả hai phương pháp: **Đệ quy (Recursive)** và **Lặp sử dụng Queue (Iterative)**.

- **Input:** Tham chiếu đến con trỏ gốc `root` của cây nhị phân.
- **Output:** Toàn bộ các nút của cây được `delete` hợp lệ, `root == nullptr` và không còn rò rỉ bộ nhớ.

## 2. Ý tưởng & Cấu trúc dữ liệu
1. **Phương pháp Đệ quy (Postorder Traversal):** Ta không thể xóa nút cha trước khi truy cập các nút con của nó. Do đó thứ tự chuẩn là duyệt hậu thứ tự (**Postorder**: Trái -> Phải -> Gốc): xóa xong cây con trái, xóa xong cây con phải rồi mới giải phóng nút hiện tại và gán về `nullptr`.
2. **Phương pháp Lặp (BFS dùng Queue):** Dùng **Hàng đợi (`std::queue<Node*>`)** duyệt theo mức. Trước khi giải phóng một nút `curr`, ta đẩy con trái và con phải của `curr` (nếu khác `nullptr`) vào hàng đợi để giữ lại tham chiếu, sau đó mới `delete curr`. Cuối cùng gán `root = nullptr`.

## 3. Các bước thực hiện giải thuật

### Cách 1: Đệ quy (`deleteTreeRecursive`)
1. **Bước 1:** Nếu `root == nullptr`, thoát ngay.
2. **Bước 2:** Gọi đệ quy xóa cây con trái `root->left` và cây con phải `root->right`.
3. **Bước 3:** Giải phóng bộ nhớ nút hiện tại bằng `delete root` và đặt `root = nullptr`.

### Cách 2: Lặp với Queue (`deleteTreeIterative`)
1. **Bước 1:** Nếu `root == nullptr`, thoát ngay.
2. **Bước 2:** Khởi tạo hàng đợi `q` và đẩy `root` vào `q`.
3. **Bước 3:** Lặp khi `q` chưa rỗng:
   - Lấy nút `curr = q.front()` và pop khỏi `q`.
   - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `q`.
   - Nếu `curr->right != nullptr`, đẩy `curr->right` vào `q`.
   - Giải phóng bộ nhớ `delete curr`.
4. **Bước 4:** Đặt `root = nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút trên cây ở cả hai cách, vì mỗi nút được ghé thăm và giải phóng đúng một lần.
- **Độ phức tạp không gian:**
  - **Đệ quy:** $O(h)$ cho call stack ($h$ là chiều cao cây; trường hợp cây lệch là $O(n)$).
  - **Lặp (Queue):** $O(w)$ với $w$ là bề rộng tối đa của cây (tệ nhất $O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Xóa cây 7 nút bằng đệ quy | Cây 7 nút `[15, 10, 20, 8, 12, 16, 25]` | `deleted=7, rootIsNull=true, liveNodes=0` |
| 2 | Xóa cây 7 nút bằng Queue (lặp) | Cây 7 nút `[15, 10, 20, 8, 12, 16, 25]` | `deleted=7, rootIsNull=true, liveNodes=0` |
| 3 | Xóa cây rỗng (đệ quy & lặp) | `nullptr` | `deleted=0, rootIsNull=true, liveNodes=0` |
| 4 | Xóa cây 1 nút bằng Queue (lặp) | Cây 1 nút `[99]` | `deleted=1, rootIsNull=true, liveNodes=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

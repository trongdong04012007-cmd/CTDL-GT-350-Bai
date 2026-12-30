# Bài 175: Inorder Tree Traversal | Iterative & Recursive (Duyệt cây nhị phân theo thứ tự giữa — Đệ quy & Khử đệ quy)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_175_inorder_tree_traversal_iterative_recursive_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân bất kỳ. Hãy cài đặt thuật toán duyệt cây theo **thứ tự giữa (Inorder Traversal: Trái → Gốc → Phải)** bằng cả hai phương pháp: **đệ quy (Recursive)** và **khử đệ quy (Iterative)** sử dụng Stack.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng các giá trị node theo đúng thứ tự duyệt Inorder.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phiên bản Đệ quy:** Gọi đệ quy duyệt cây con trái, sau đó ghi nhận giá trị node hiện tại, cuối cùng gọi đệ quy duyệt cây con phải.
- **Phiên bản Khử đệ quy:** Vì thứ tự duyệt là *Trái → Gốc → Phải*, ta dùng ngăn xếp **`std::stack<const Node*>`** để lưu lại các node tổ tiên trên đường đi xuống nhánh trái tận cùng. Khi không thể đi sang trái được nữa (`curr == nullptr`), ta lấy node trên đỉnh stack ra thăm và chuyển hướng sang nhánh con phải của node đó.

## 3. Các bước thực hiện giải thuật
### A. Phiên bản Đệ quy (`inorderRecursive`)
1. **Bước 1:** Nếu `root == nullptr`, dừng lại và quay về.
2. **Bước 2:** Duyệt cây con trái `root->left`.
3. **Bước 3:** Thêm `root->data` vào danh sách kết quả.
4. **Bước 4:** Duyệt cây con phải `root->right`.

### B. Phiên bản Khử đệ quy (`inorderIterative`)
1. **Bước 1:** Khởi tạo vector `out`, ngăn xếp `std::stack<const Node*> st` và con trỏ `curr = root`.
2. **Bước 2:** Lặp khi `!st.empty() || curr != nullptr`:
   - Nếu `curr != nullptr`: đẩy `curr` vào `st` và di chuyển sang trái `curr = curr->left`.
   - Ngược lại (`curr == nullptr`):
     - Lấy `curr = st.top()` và gọi `st.pop()`.
     - Ghi nhận `curr->data` vào `out`.
     - Chuyển sang nhánh phải `curr = curr->right`.
3. **Bước 3:** Trả về `out`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong cây, vì mỗi node được thăm và xử lý đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao của cây (cho call stack ở bản đệ quy và `std::stack` ở bản khử đệ quy). Trong trường hợp xấu nhất cây bị lệch hoàn toàn, $H = N$ nên độ phức tạp không gian là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân tổng quát nhiều nhánh | `[1, 2, 3, 4, null, 5, 6, null, null, 7, 8]` | `[4, 2, 1, 7, 5, 8, 3, 6]` |
| 2 | Cây rỗng | `[]` | `[]` |
| 3 | Cây chỉ có 1 node | `[42]` | `[42]` |
| 4 | Cây lệch trái hoàn toàn | `[4, 3, null, 2, null, 1]` | `[1, 2, 3, 4]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

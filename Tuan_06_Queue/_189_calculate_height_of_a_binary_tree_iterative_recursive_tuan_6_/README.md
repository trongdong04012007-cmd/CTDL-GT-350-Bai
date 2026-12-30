# Bài 189: Calculate height of a binary tree | Iterative & Recursive (Tính chiều cao cây nhị phân bằng lặp và đệ quy)

- **Tuần:** Tuần 6 — Binary Tree, Queue
- **Thư mục:** `_189_calculate_height_of_a_binary_tree_iterative_recursive_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân với con trỏ gốc `root`. Yêu cầu tính chiều cao (height) của cây bằng cả hai phương pháp: **Đệ quy (Recursive)** và **Lặp sử dụng Queue (Iterative)**.

Quy ước chiều cao (theo số nút trên đường đi dài nhất từ gốc đến nút lá):
- Cây rỗng (`root == nullptr`) có chiều cao là `0`.
- Cây chỉ có một nút gốc có chiều cao là `1`.

- **Input:** Con trỏ gốc `root` của cây nhị phân.
- **Output:** Số nguyên biểu diễn chiều cao của cây.

## 2. Ý tưởng & Cấu trúc dữ liệu
1. **Phương pháp Đệ quy (DFS):** Chiều cao của một cây bằng `1 + max(chiều cao cây con trái, chiều cao cây con phải)`. Trường hợp cơ sở là cây rỗng trả về `0`.
2. **Phương pháp Lặp (BFS dùng Queue):** Duyệt cây theo từng mức (level-order). Ở mỗi vòng lặp bên ngoài, số phần tử hiện có trong `std::queue` chính là số lượng nút của tầng hiện tại. Khi xử lý hết toàn bộ nút ở tầng đó và đẩy các nút con của chúng vào hàng đợi, ta tăng biến đếm chiều cao lên `1`.

## 3. Các bước thực hiện giải thuật

### Cách 1: Đệ quy (`heightRecursive`)
1. **Bước 1:** Nếu `root == nullptr`, trả về `0`.
2. **Bước 2:** Gọi đệ quy tính chiều cao nhánh trái `leftHeight = heightRecursive(root->left)` và nhánh phải `rightHeight = heightRecursive(root->right)`.
3. **Bước 3:** Trả về `1 + std::max(leftHeight, rightHeight)`.

### Cách 2: Lặp với Queue (`heightIterative`)
1. **Bước 1:** Nếu `root == nullptr`, trả về `0`.
2. **Bước 2:** Khởi tạo hàng đợi `q`, đẩy `root` vào `q` và gán `height = 0`.
3. **Bước 3:** Khi `q` chưa rỗng:
   - Lấy kích thước tầng hiện tại `levelSize = q.size()`.
   - Lặp `levelSize` lần: lấy nút `curr = q.front()`, pop khỏi `q`, nếu có `curr->left` hoặc `curr->right` thì đẩy vào `q`.
   - Tăng `height` thêm `1`.
4. **Bước 4:** Trả về `height`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ cho cả hai cách (với $n$ là số nút của cây), vì mỗi nút được thăm đúng một lần.
- **Độ phức tạp không gian:**
  - **Đệ quy:** $O(h)$ cho ngăn xếp lời gọi hàm ($h$ là chiều cao cây; tệ nhất $O(n)$ khi cây bị lệch).
  - **Lặp (Queue):** $O(w)$ với $w$ là bề rộng lớn nhất của cây (tệ nhất $O(n)$ ở tầng đáy của cây nhị phân đầy đủ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây cân bằng 7 nút (3 tầng) | `[15, 10, 20, 8, 12, 16, 25]` | `3` |
| 2 | Cây rỗng | `nullptr` | `0` |
| 3 | Cây chỉ gồm 1 nút gốc | `[42]` | `1` |
| 4 | Cây lệch trái 4 tầng | `1 -> 2 -> 3 -> 4` | `4` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

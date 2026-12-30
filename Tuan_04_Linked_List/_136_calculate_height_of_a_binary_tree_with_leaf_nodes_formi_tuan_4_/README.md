# Bài 136: Calculate height of a binary tree with leaf nodes forming a circular doubly linked list (Tính chiều cao cây nhị phân có các nút lá tạo thành danh sách liên kết đôi vòng)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Binary Tree, Linked List)
- **Thư mục:** `_136_calculate_height_of_a_binary_tree_with_leaf_nodes_formi_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân đặc biệt, trong đó toàn bộ các **nút lá** được liên kết với nhau theo thứ tự từ trái sang phải để tạo thành một **danh sách liên kết đôi vòng (Circular Doubly Linked List)**. Cụ thể, với mỗi nút lá `u`, con trỏ `u->left` trỏ tới nút lá liền trước và `u->right` trỏ tới nút lá liền sau.

- **Đầu vào (Input):** Con trỏ `root` trỏ tới nút gốc của cây nhị phân nói trên.
- **Đầu ra (Output):** Chiều cao của cây (tính theo số nút trên đường đi dài nhất từ gốc đến nút lá; cây rỗng có chiều cao `0`, cây chỉ có 1 nút có chiều cao `1`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Vấn đề chính:** Thông thường ta nhận biết nút lá bằng điều kiện `node->left == nullptr && node->right == nullptr`. Tuy nhiên, trong cây này các con trỏ `left` và `right` của nút lá không bằng `nullptr` mà tạo thành vòng liên kết đôi. Nếu đệ quy bình thường không kiểm tra nút lá, chương trình sẽ bị lặp vô hạn giữa các nút lá.
- **Cách nhận biết nút lá chính xác:** Một nút `node` là nút lá khi và chỉ khi:
  `(node->left != nullptr && node->left->right == node) && (node->right != nullptr && node->right->left == node)`
  Điều kiện này đúng cả khi cây chỉ có đúng 1 nút lá (vì khi đó `node->left == node` và `node->right == node`). Ngược lại, với nút trong bình thường, con trái hoặc con phải của nó không bao giờ dùng con trỏ `right`/`left` để trỏ ngược lại cha.
- **Cấu trúc dữ liệu:** Cấu trúc `Node` gồm `data`, `left`, `right`, kết hợp `std::unordered_set<Node*>` khi giải phóng bộ nhớ để tránh giải phóng trùng lặp hoặc lặp vòng trên các con trỏ lá.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Kiểm tra nút rỗng):** Nếu `root == nullptr`, trả về `0`.
2. **Bước 2 (Kiểm tra nút lá):** Gọi `isLeaf(root)` kiểm tra hai điều kiện đối xứng `root->left != nullptr && root->left->right == root` và `root->right != nullptr && root->right->left == root`. Nếu đúng, trả về `1`.
3. **Bước 3 (Đệ quy tính chiều cao nhánh con):** Nếu `root` là nút trong, tính đệ quy chiều cao cây con trái `leftH = maxHeight(root->left)` và cây con phải `rightH = maxHeight(root->right)`.
4. **Bước 4 (Tổng hợp kết quả):** Trả về `1 + std::max(leftH, rightH)`.
5. **Bước 5 (Giải phóng bộ nhớ):** Duyệt cây bằng `freeTree` có kiểm tra `isLeaf` trước khi đi sâu xuống con để tránh đi theo con trỏ vòng giữa các lá.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút trong cây, do mỗi nút được thăm đúng một lần.
- **Độ phức tạp không gian:** $O(h)$, với $h$ là chiều cao của cây cho ngăn xếp đệ quy (trường hợp xấu nhất cây lệch là $O(n)$, cây cân bằng là $O(\log n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân thông thường | `1->(2,3)`, `2->(4,5)`, `4->(6,null)`, lá `6<->5<->3` | `4` |
| 2 | Cây chỉ có 1 nút gốc (là nút lá) | `10` với `10->left = 10`, `10->right = 10` | `1` |
| 3 | Cây rỗng | `nullptr` | `0` |
| 4 | Cây lệch có 3 nút, 1 lá duy nhất | `1->left=2`, `2->right=3`, lá `3<->3` | `3` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

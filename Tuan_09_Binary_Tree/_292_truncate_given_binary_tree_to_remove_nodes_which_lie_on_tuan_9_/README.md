# Bài 292: Truncate given binary tree to remove nodes which lie on a path having sum less than K (Cắt tỉa cây nhị phân loại bỏ các nút nằm trên đường đi có tổng nhỏ hơn K)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_292_truncate_given_binary_tree_to_remove_nodes_which_lie_on_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân và một số nguyên `K`. Một nút bị xóa nếu mọi đường đi từ gốc đến lá đi qua nút đó đều có tổng giá trị nhỏ hơn `K` (tức là một nút được giữ lại khi và chỉ khi tồn tại ít nhất một đường đi từ gốc đến lá đi qua nó có tổng $\ge K$).
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân và ngưỡng tổng `K`.
- **Đầu ra (Output):** Con trỏ nút gốc mới của cây sau khi cắt tỉa và giải phóng các nút bị loại bỏ.

## 2. Ý tưởng & Cấu trúc dữ liệu
Kết hợp truyền tổng tích lũy từ trên xuống (**Top-down**) và cắt tỉa từ dưới lên (**Bottom-up / Postorder**):
- Cần phân biệt nút vốn là **nút lá ban đầu** với nút trở thành không có con do cả hai nhánh con đều bị cắt tỉa.
- Nếu nút ban đầu là lá: giữ lại nếu `currentSum >= K`, ngược lại xóa.
- Nếu nút ban đầu là nút trong (có ít nhất 1 con): sau khi cắt tỉa đệ quy hai cây con, nếu cả hai cây con đều thành `nullptr`, nghĩa là không còn đường đi hợp lệ nào đi qua nút này nên phải xóa nút này luôn (kể cả khi tổng tích lũy tại chính nút đó $\ge K$, điều này giúp giải thuật đúng với cả trường hợp cây chứa số âm).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Trong `truncateHelper(root, k, currentSum)`, nếu `root == nullptr` trả về `nullptr`.
2. **Bước 2:** Cập nhật `currentSum += root->data`.
3. **Bước 3:** Nếu `root` ban đầu là nút lá (`left == nullptr && right == nullptr`): kiểm tra nếu `currentSum < k` thì giải phóng `root` và trả về `nullptr`; ngược lại trả về `root`.
4. **Bước 4:** Gọi đệ quy cắt tỉa hai nhánh con: `root->left = truncateHelper(root->left, k, currentSum)` và `root->right = truncateHelper(root->right, k, currentSum)`.
5. **Bước 5:** Sau khi cắt tỉa hai nhánh con, nếu `root->left == nullptr && root->right == nullptr`, giải phóng `root` và trả về `nullptr`; ngược lại trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút được thăm và kiểm tra đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây cho ngăn xếp đệ quy (trung bình $O(\log N)$, xấu nhất $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Cây tiêu chuẩn với `K = 20` | `[6, 3, 8, null, null, 4, 2, 1, 7, null, 3], K = 20` | `[6, 4, 7, 8]` |
| 2 | Cắt tỉa toàn bộ cây khi `K` lớn | `[1, 2, 3], K = 10` | `[]` |
| 3 | Cây chứa số âm làm tổng đến lá giảm | `[10, -8, -2, null, null, null, 1], K = 5` | `[10, -2, 1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

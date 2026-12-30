# Bài 301: Count all subtrees having same value of nodes in a binary tree (Đếm tất cả các cây con có các nút cùng giá trị)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_301_count_all_subtrees_having_same_value_of_nodes_in_a_bina_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy đếm tổng số cây con (univalued subtrees) mà tất cả các nút bên trong cây con đó đều có cùng một giá trị. Lưu ý rằng mỗi nút lá đơn lẻ luôn được tính là một cây con hợp lệ có kích thước bằng `1`.

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.  
**Đầu ra (Output):** Số nguyên là tổng số cây con đồng giá trị.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cây nhị phân dùng con trỏ `Node` và ngăn xếp đệ quy (Post-order DFS).
- **Ý tưởng giải thuật:**
  - Một cây con gốc `root` có tất cả các nút bằng nhau khi và chỉ khi:
    1. Cây con trái và cây con phải của nó đều là cây con đồng giá trị (hoặc rỗng).
    2. Nếu tồn tại con trái thì `root->left->val == root->val`.
    3. Nếu tồn tại con phải thì `root->right->val == root->val`.
  - Ta cần dùng **Post-order DFS** và luôn gọi đệ quy cho cả hai nhánh trái và phải trước khi kiểm tra điều kiện (tránh short-circuit `&&` làm bỏ sót việc đếm các cây con hợp lệ ở nhánh phải).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo biến đếm `count = 0` và gọi hàm `isUnivalSubtree(root, count)`.
2. **Bước 2 (Điều kiện dừng):** Nếu `root == nullptr`, trả về `true` (cây rỗng coi như không vi phạm tính đồng nhất).
3. **Bước 3 (Duyệt hai nhánh con):** Gọi `leftUnival = isUnivalSubtree(root->left, count)` và `rightUnival = isUnivalSubtree(root->right, count)`.
4. **Bước 4 (Kiểm tra tại nút hiện tại):**
   - Nếu `!leftUnival || !rightUnival`, trả về `false`.
   - Nếu `root->left != nullptr && root->left->val != root->val`, trả về `false`.
   - Nếu `root->right != nullptr && root->right->val != root->val`, trả về `false`.
5. **Bước 5:** Tăng `count` lên `1` và trả về `true`. Kết quả cuối cùng là `count`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút của cây, vì mỗi nút được xét đúng một lần trong quá trình duyệt Post-order.
- **Độ phức tạp không gian:** $\mathcal{O}(h)$ cho ngăn xếp lời gọi đệ quy, với $h$ là chiều cao của cây ($\mathcal{O}(\log n)$ nếu cân bằng, $\mathcal{O}(n)$ nếu cây suy biến).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây hỗn hợp có 4 cây con đồng giá trị | `[5, 1, 5, 5, 5, null, 5]` | `4` |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[9]` | `0` và `1` |
| 3 | Cây đồng nhất 5 nút (số âm) và cây 4 nút khác nhau | Cây 5 nút `[-3]` và cây `[1, 2, 3, 4]` | `5` và `2` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

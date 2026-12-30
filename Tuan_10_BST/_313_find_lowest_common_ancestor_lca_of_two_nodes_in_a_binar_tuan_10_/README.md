# Bài 313: Find Lowest Common Ancestor (LCA) of two nodes in a Binary Search Tree (Tìm tổ tiên chung thấp nhất của hai nút trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_313_find_lowest_common_ancestor_lca_of_two_nodes_in_a_binar_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và hai khóa `n1`, `n2`. Hãy tìm **tổ tiên chung thấp nhất (Lowest Common Ancestor - LCA)** của hai nút mang giá trị `n1` và `n2`. Một nút có thể là tổ tiên của chính nó. Nếu một trong hai khóa không tồn tại trong BST, trả về `NULL`.

- **Input:** Con trỏ gốc `root` của BST và hai số nguyên `n1`, `n2`.
- **Output:** Con trỏ tới nút LCA (hoặc `NULL` nếu cây rỗng / thiếu khóa).

## 2. Ý tưởng & Cấu trúc dữ liệu
Khác với cây nhị phân thông thường, tính chất thứ tự của BST cho phép xác định ngay hướng rẽ tại mỗi nút `curr` mà không cần tìm kiếm cả hai nhánh:
- Nếu cả `n1` và `n2` đều **nhỏ hơn** `curr->data`, LCA chắc chắn nằm trong **cây con trái**.
- Nếu cả `n1` và `n2` đều **lớn hơn** `curr->data`, LCA chắc chắn nằm trong **cây con phải**.
- Ngược lại (`n1` và `n2` nằm về hai phía khác nhau hoặc một trong hai bằng `curr->data`), `curr` chính là **điểm phân tách đầu tiên từ trên xuống**, tức là LCA.

Ta kiểm tra sự tồn tại của cả `n1` và `n2` trước khi tìm điểm phân tách để đảm bảo tính đúng đắn khi có khóa không thuộc cây.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `contains(root, n1)` và `contains(root, n2)`. Nếu một trong hai trả về `false`, trả về `nullptr`.
2. **Bước 2:** Khởi tạo `curr = root`.
3. **Bước 3:** Trong vòng lặp `while (curr != nullptr)`:
   - Nếu `n1 < curr->data && n2 < curr->data`: `curr = curr->left`.
   - Ngược lại nếu `n1 > curr->data && n2 > curr->data`: `curr = curr->right`.
   - Ngược lại: trả về `curr`.
4. **Bước 4:** Nếu thoát vòng lặp, trả về `nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(h)$ với $h$ là chiều cao của BST ($O(\log n)$ với cây cân bằng, $O(n)$ với cây lệch).
- **Độ phức tạp không gian:** $O(1)$ do dùng vòng lặp, không dùng ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST chuẩn (hai nhánh, qua gốc, một nút là tổ tiên nút kia) | BST `[15, 10, 20, 8, 12, 16, 25]`, các cặp `(8, 12)`, `(8, 25)`, `(10, 12)` | `10`, `15`, `10` |
| 2 | Cây rỗng, cây 1 nút, khóa không tồn tại | Cây rỗng `(1, 2)`; BST `[5]` với `(5, 5)` và `(5, 99)` | `NULL`, `5`, `NULL` |
| 3 | BST chứa các khóa âm | BST `[-20, -30, -10, -15, -5]`, các cặp `(-15, -5)`, `(-30, -5)` | `-10`, `-20` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

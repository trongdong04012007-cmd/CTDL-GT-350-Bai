# Bài 283: Find Lowest Common Ancestor (LCA) of two nodes in a binary tree (Tìm tổ tiên chung gần nhất của hai nút trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_283_find_lowest_common_ancestor_lca_of_two_nodes_in_a_binar_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân (với các giá trị nút phân biệt) và hai giá trị `n1`, `n2`. Hãy tìm **tổ tiên chung gần nhất (Lowest Common Ancestor — LCA)** của hai nút có giá trị `n1` và `n2` trong cây. Một nút được phép là tổ tiên của chính nó. Nếu một trong hai nút không tồn tại trong cây, trả về `nullptr`.

- **Input:** Con trỏ nút gốc `root` và hai số nguyên `n1`, `n2`.
- **Output:** Con trỏ tới nút LCA nếu cả hai nút đều tồn tại trong cây, ngược lại trả về `nullptr`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **duyệt DFS theo thứ tự sau (Post-order)** kết hợp hai biến cờ `found1` và `found2`:
- Khi duyệt theo thứ tự sau (`left` → `right` → `root`), ta luôn kiểm tra xong cả hai cây con trước khi kiểm tra `root->data`. Nhờ đó, ngay cả khi `n1` là tổ tiên của `n2`, biến `found2` vẫn được đánh dấu chính xác trước khi hàm trả về `n1`.
- Tại một nút `root`:
  - Nếu `root->data == n1` hoặc `root->data == n2`, đánh dấu cờ tương ứng (`found1` hoặc `found2`) và trả về `root`.
  - Nếu cả cây con trái và cây con phải đều trả về con trỏ khác `nullptr`, chứng tỏ `n1` và `n2` nằm ở hai nhánh khác nhau → `root` chính là LCA.
  - Nếu chỉ một bên trả về khác `nullptr`, truyền tiếp kết quả đó lên trên.
- Cuối cùng, chỉ trả về con trỏ LCA nếu `found1 && found2` đều đúng.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Khởi tạo `found1 = false`, `found2 = false` và gọi `findLCAHelper(root, n1, n2, found1, found2)`.
- **Bước 2:** Trong `findLCAHelper`, nếu `root == nullptr`, trả về `nullptr`.
- **Bước 3:** Gọi đệ quy lấy kết quả `leftLCA` từ `root->left` và `rightLCA` từ `root->right`.
- **Bước 4:** Nếu `root->data == n1`, đặt `found1 = true` (và nếu `n1 == n2`, đặt luôn `found2 = true`) rồi trả về `root`. Tương tự nếu `root->data == n2`, đặt `found2 = true` và trả về `root`.
- **Bước 5:** Nếu cả `leftLCA` và `rightLCA` khác `nullptr`, trả về `root`. Ngược lại, trả về nhánh khác `nullptr` (hoặc `nullptr` nếu cả hai đều rỗng).
- **Bước 6:** Tại hàm chính `findLCA`, nếu `found1 && found2` thì trả về `lca`, ngược lại trả về `nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của cây, vì chỉ cần duyệt cây đúng một lần.
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của cây cho ngăn xếp gọi đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: khác nhánh & quan hệ tổ tiên | Cây 8 nút; `LCA(4, 7)` và `LCA(3, 8)` | `1` và `3` |
| 2 | Biên: cây rỗng, nút không tồn tại, 2 nút trùng nhau | `empty(1, 2)`, `missing(4, 99)`, `same(7, 7)` | `nullptr`, `nullptr`, `7` |
| 3 | Đặc biệt: cây có giá trị âm | Cây gồm `[-10, -5, 20, -20, -1, -30]`, tìm `LCA(-20, -30)` | `-5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

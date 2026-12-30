# Bài 319: Find inorder successor for given key in a BST (Tìm nút kế tiếp theo thứ tự duyệt giữa trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_319_find_inorder_successor_for_given_key_in_a_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân tìm kiếm (Binary Search Tree — BST) và một khóa số nguyên `key`. Hãy tìm **Inorder Successor** của `key` trong BST, tức là nút có giá trị nhỏ nhất nhưng lớn hơn hẳn `key` theo thứ tự duyệt giữa (LNR - Left, Node, Right).
- **Đầu vào (Input):** Con trỏ gốc `root` của BST và giá trị nguyên `key`.
- **Đầu ra (Output):** Con trỏ tới nút có giá trị nhỏ nhất `> key`, hoặc `nullptr` (`NULL`) nếu không tồn tại phần tử nào lớn hơn `key` trong cây.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cây nhị phân tìm kiếm (BST) với mỗi `Node` gồm `val`, con trỏ `left` và `right`.
- **Ý tưởng giải thuật:** Nhờ tính chất BST (nhánh trái `< nút gốc < nhánh phải`), ta không cần duyệt toàn bộ cây mà chỉ đi một đường từ gốc xuống trong `O(h)` (`h` là chiều cao cây):
  - Nếu `key < curr->val`: `curr` lớn hơn `key`, nên `curr` là một ứng cử viên cho `successor`. Lưu `successor = curr` rồi đi sang trái (`curr = curr->left`) để xem có giá trị nào nhỏ hơn `curr->val` nhưng vẫn lớn hơn `key` hay không.
  - Nếu `key > curr->val`: đi sang phải (`curr = curr->right`) để tìm giá trị lớn hơn.
  - Nếu `key == curr->val`:
    - Nếu `curr->right != nullptr`, `successor` chính là nút nhỏ nhất (trái nhất) của cây con bên phải `curr->right`.
    - Nếu `curr->right == nullptr`, `successor` chính là nút tổ tiên gần nhất mà tại đó ta rẽ sang nhánh trái (đã được cập nhật ở biến `successor`).
  - Thuật toán cũng xử lý tự nhiên trường hợp `key` không có mặt trong BST bằng cách trả về phần tử nhỏ nhất lớn hơn `key`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `successor = nullptr` và con trỏ duyệt `curr = root`.
2. **Bước 2:** Lặp trong khi `curr != nullptr`:
   - Nếu `key < curr->val`: gán `successor = curr`, sau đó `curr = curr->left`.
   - Ngược lại nếu `key > curr->val`: gán `curr = curr->right`.
   - Ngược lại (`key == curr->val`): nếu `curr->right != nullptr`, tìm nút trái nhất trong `curr->right` bằng `findMin(curr->right)` và gán vào `successor`; sau đó thoát vòng lặp (`break`).
3. **Bước 3:** Trả về `successor`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** `O(h)` với `h` là chiều cao của BST (`O(log N)` nếu cây cân bằng, `O(N)` trong trường hợp cây lệch hoàn toàn), vì ở mỗi bước ta luôn đi sâu xuống một tầng của cây.
- **Độ phức tạp không gian:** `O(1)` bộ nhớ phụ cho hàm tìm kiếm lặp (không dùng đệ quy nên không tốn ngăn xếp).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1a | Nút có cây con phải | BST `[15, 10, 20, 8, 12, 16, 25]`, `key = 10` | `12` |
| 1b | Nút lá, successor là tổ tiên | BST `[15, 10, 20, 8, 12, 16, 25]`, `key = 12` | `15` |
| 1c | Phần tử lớn nhất (không có successor) | BST `[15, 10, 20, 8, 12, 16, 25]`, `key = 25` | `NULL` |
| 1d | Khóa không nằm trong BST | BST `[15, 10, 20, 8, 12, 16, 25]`, `key = 14` | `15` |
| 2a | Cây rỗng | BST `[]`, `key = 10` | `NULL` |
| 2b | Cây chỉ có 1 nút | BST `[42]`, `key = 42` | `NULL` |
| 3a | BST lệch chứa số âm | BST `[-10, -20, -5, -15, -3]`, `key = -15` | `-10` |
| 3b | BST lệch chứa số âm | BST `[-10, -20, -5, -15, -3]`, `key = -5` | `-3` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

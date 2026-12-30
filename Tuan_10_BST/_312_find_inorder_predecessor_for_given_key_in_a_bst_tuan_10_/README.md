# Bài 312: Find inorder predecessor for given key in a BST (Tìm nút tiền nhiệm theo thứ tự giữa của một khóa trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_312_find_inorder_predecessor_for_given_key_in_a_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một giá trị khóa `key`. Hãy tìm **tiền nhiệm inorder (inorder predecessor)** của `key` trong BST — tức là nút có giá trị lớn nhất nhưng nhỏ hơn `key` khi duyệt cây theo thứ tự LNR (Left - Node - Right). Nếu không tồn tại (chẳng hạn `key` là phần tử nhỏ nhất hoặc cây rỗng), trả về `NULL`.

- **Input:** Con trỏ gốc `root` của BST và số nguyên `key`.
- **Output:** Con trỏ tới nút tiền nhiệm (hoặc `NULL` nếu không tồn tại).

## 2. Ý tưởng & Cấu trúc dữ liệu
Dựa trên tính chất BST, khi tìm `key` từ gốc xuống:
1. Nếu `key` có mặt tại nút `curr` và `curr->left` khác `NULL`, nút tiền nhiệm chính là **nút lớn nhất trong cây con trái** (đi sang phải hết mức từ `curr->left`).
2. Nếu `curr->left == NULL` (hoặc `key` không nằm trực tiếp tại một nút có con trái), nút tiền nhiệm chính là **tổ tiên sâu nhất mà từ đó ta rẽ sang nhánh phải** để đi xuống `key`.

Ta sử dụng cài đặt **lặp (iterative)** chỉ dùng 2 con trỏ `curr` và `prec` nên không tốn bộ nhớ ngăn xếp đệ quy.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `prec = nullptr` và `curr = root`.
2. **Bước 2:** Lặp khi `curr != nullptr`:
   - Nếu `key == curr->data`: kiểm tra `curr->left`. Nếu `curr->left != nullptr`, trả về nút lớn nhất bên trong `curr->left`; ngược lại kết thúc vòng lặp và trả về `prec`.
   - Nếu `key < curr->data`: di chuyển sang trái (`curr = curr->left`).
   - Nếu `key > curr->data`: cập nhật `prec = curr` (vì `curr->data < key`), rồi di chuyển sang phải (`curr = curr->right`).
3. **Bước 3:** Trả về `prec`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(h)$ với $h$ là chiều cao của BST ($O(\log n)$ nếu cây cân bằng, $O(n)$ nếu cây bị lệch hoàn toàn).
- **Độ phức tạp không gian:** $O(1)$ vì giải thuật dùng vòng lặp với số lượng biến con trỏ hằng số.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST chuẩn, khóa có con trái, chỉ có tổ tiên, và khóa nhỏ nhất | BST `[15, 10, 20, 8, 12, 16, 25]`, các khóa `15`, `10`, `16`, `8` | `12`, `8`, `15`, `NULL` |
| 2 | Cây rỗng và cây chỉ có 1 nút | Cây rỗng với `key = 10`; BST `[42]` với `key = 42` | `NULL`, `NULL` |
| 3 | BST chứa khóa âm và khóa không tồn tại trong cây | BST `[-10, -20, -5, -15, -3]`, các khóa `-15`, `-3`, `-4` | `-20`, `-5`, `-5` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

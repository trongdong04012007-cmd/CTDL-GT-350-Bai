# Bài 307: Insertion in BST (Chèn phần tử vào cây tìm kiếm nhị phân)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_307_insertion_in_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một khóa số nguyên `key`. Hãy chèn `key` vào đúng vị trí trong cây sao cho vẫn bảo toàn tính chất BST (nhánh trái nhỏ hơn gốc, nhánh phải lớn hơn gốc). Nếu khóa đã tồn tại trong cây thì bỏ qua.

- **Đầu vào:** Gốc cây `Node* root` và khóa cần chèn `key`.
- **Đầu ra:** Con trỏ gốc `Node*` của cây BST sau khi chèn.

## 2. Ý tưởng & Cấu trúc dữ liệu
Mọi khóa mới khi chèn vào BST luôn trở thành một **nút lá mới** ở vị trí phù hợp bằng cách so sánh khóa cần chèn với giá trị tại nút hiện tại:
- Nếu cây (hoặc nhánh con) rỗng: tạo nút mới chứa `key` và trả về.
- Nếu `key < root->data`: đệ quy chèn vào cây con trái.
- Nếu `key > root->data`: đệ quy chèn vào cây con phải.
- Nếu `key == root->data`: không tạo thêm nút để tránh trùng khóa.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện dừng: nếu `root == nullptr`, cấp phát và trả về `new Node(key)`.
2. **Bước 2:** So sánh `key` với `root->data`:
   - Nếu `key < root->data`, gán `root->left = insertBST(root->left, key)`.
   - Nếu `key > root->data`, gán `root->right = insertBST(root->right, key)`.
3. **Bước 3:** Trả về con trỏ `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(H)$ với $H$ là chiều cao của cây — trung bình $O(\log N)$ nếu cây cân bằng, và $O(N)$ trong trường hợp xấu nhất khi cây suy biến thành đường thẳng.
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Thứ tự chèn) | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Chèn tập khóa tiêu chuẩn | `[15, 10, 20, 8, 12, 16, 25]` | `[8, 10, 12, 15, 16, 20, 25]` |
| 2 | Chèn khóa trùng lặp và số âm | `[0, -5, 10, -5, 0, 3, -10]` | `[-10, -5, 0, 3, 10]` |
| 3 | Chèn 1 phần tử | `[42]` | `[42]` |
| 4 | Danh sách khóa rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 309: Deletion from BST (Xóa phần tử khỏi cây tìm kiếm nhị phân)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_309_deletion_from_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một khóa số nguyên `key`. Hãy xóa nút có giá trị bằng `key` khỏi cây (nếu tồn tại) đồng thời duy trì tính chất hợp lệ của BST và giải phóng bộ nhớ nút bị xóa.

- **Đầu vào:** Gốc cây `Node* root` và khóa cần xóa `key`.
- **Đầu ra:** Con trỏ gốc `Node*` của cây sau khi thực hiện xóa.

## 2. Ý tưởng & Cấu trúc dữ liệu
Khi tìm được nút có `data == key`, cần xử lý đầy đủ 3 trường hợp:
1. **Nút lá (0 con):** Xóa nút và trả về `nullptr`.
2. **Nút có 1 con:** Lưu lại con duy nhất (trái hoặc phải), giải phóng nút hiện tại và trả về con đó.
3. **Nút có đủ 2 con:** Tìm nút nhỏ nhất ở cây con phải (**inorder successor**), chép giá trị của nó vào nút hiện tại, rồi đệ quy xóa nút successor đó khỏi cây con phải (nút successor chắc chắn có tối đa 1 con phải nên dễ dàng xóa).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `nullptr`.
2. **Bước 2:** Tìm nút cần xóa:
   - Nếu `key < root->data`, gán `root->left = deleteFromBST(root->left, key)`.
   - Nếu `key > root->data`, gán `root->right = deleteFromBST(root->right, key)`.
3. **Bước 3:** Khi `key == root->data`:
   - Nếu `root->left == nullptr`, lưu `temp = root->right`, `delete root`, trả về `temp`.
   - Nếu `root->right == nullptr`, lưu `temp = root->left`, `delete root`, trả về `temp`.
   - Nếu có cả 2 con: tìm `succ = findMinNode(root->right)`, gán `root->data = succ->data`, rồi gán `root->right = deleteFromBST(root->right, succ->data)`.
4. **Bước 4:** Trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(H)$ với $H$ là chiều cao cây ($O(\log N)$ trung bình, $O(N)$ trường hợp xấu nhất khi cây suy biến).
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (BST gốc `[15,10,20,8,12,16,25]`, khóa xóa) | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Xóa nút lá | Xóa `8` | `[10, 12, 15, 16, 20, 25]` |
| 2 | Xóa nút có 1 con | Thêm `9`, xóa `8` | `[9, 10, 12, 15, 16, 20, 25]` |
| 3 | Xóa nút có 2 con (gốc) | Xóa `15` | `[8, 10, 12, 16, 20, 25]` |
| 4 | Xóa khóa không tồn tại | Xóa `99` | `[8, 10, 12, 15, 16, 20, 25]` |
| 5 | Xóa trên cây rỗng | Cây rỗng, xóa `10` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

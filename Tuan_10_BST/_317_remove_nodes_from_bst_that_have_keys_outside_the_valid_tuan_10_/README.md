# Bài 317: Remove nodes from BST that have keys outside the valid range (Xóa các nút có khóa nằm ngoài khoảng hợp lệ trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_317_remove_nodes_from_bst_that_have_keys_outside_the_valid_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một đoạn giá trị hợp lệ `[low, high]`. Hãy loại bỏ tất cả các nút có giá trị khóa nhỏ hơn `low` hoặc lớn hơn `high`, đồng thời đảm bảo cây kết quả vẫn là một BST hợp lệ chứa toàn bộ các nút trong `[low, high]`.

- **Input:** Con trỏ gốc `root` của BST và hai số nguyên `low`, `high` ($low \le high$).
- **Output:** Con trỏ gốc của BST sau khi đã cắt tỉa (kiểm chứng bằng dãy duyệt Inorder).

## 2. Ý tưởng & Cấu trúc dữ liệu
Nhờ tính chất thứ tự của BST, ta thực hiện cắt tỉa đệ quy theo hướng từ gốc xuống (kết hợp giải phóng bộ nhớ nhánh bị cắt):
- Nếu `root->data < low`: bản thân `root` và **toàn bộ cây con trái** đều nhỏ hơn `low`, do đó ta giải phóng `root->left`, xóa `root`, và trả về kết quả cắt tỉa của `root->right`.
- Nếu `root->data > high`: bản thân `root` và **toàn bộ cây con phải** đều lớn hơn `high`, do đó ta giải phóng `root->right`, xóa `root`, và trả về kết quả cắt tỉa của `root->left`.
- Nếu `low <= root->data <= high`: giữ lại `root` và gọi đệ quy cắt tỉa cả `root->left` lẫn `root->right`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `nullptr`.
2. **Bước 2:** Nếu `root->data < low`: gọi `freeBST(root->left)`, tính `rightTrimmed = trimBST(root->right, low, high)`, `delete root` và trả về `rightTrimmed`.
3. **Bước 3:** Nếu `root->data > high`: gọi `freeBST(root->right)`, tính `leftTrimmed = trimBST(root->left, low, high)`, `delete root` và trả về `leftTrimmed`.
4. **Bước 4:** Ngược lại (`low <= root->data <= high`), gán `root->left = trimBST(root->left, low, high)` và `root->right = trimBST(root->right, low, high)`, rồi trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút trong BST (mỗi nút được thăm đúng một lần để giữ lại hoặc giải phóng).
- **Độ phức tạp không gian:** $O(h)$ cho ngăn xếp đệ quy (với $h$ là chiều cao cây).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Cắt tỉa một phần BST chuẩn | BST `[15, 10, 20, 8, 12, 16, 25]`, `[9, 22]` | `[10, 12, 15, 16, 20]` |
| 2 | Cây rỗng, loại toàn bộ, giữ toàn bộ | Cây rỗng `[5, 15]`; BST 7 nút với `[100, 200]` và `[0, 50]` | `[]`, `[]`, `[8, 10, 12, 15, 16, 20, 25]` |
| 3 | BST chứa khóa âm và dương | BST `[-10, -20, -5, -15, -1, 5]`, `[-15, -1]` | `[-15, -10, -5, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

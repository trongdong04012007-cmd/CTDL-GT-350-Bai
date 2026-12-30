# Bài 305: Determine if given Binary Tree is a BST or not (Kiểm tra cây nhị phân có phải BST hay không)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_305_determine_if_given_binary_tree_is_a_bst_or_not_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân chứa các giá trị số nguyên. Hãy xác định xem cây đã cho có thỏa mãn tính chất của **Cây tìm kiếm nhị phân (BST)** hay không: với mọi nút, mọi giá trị trong cây con trái đều nhỏ hơn hẳn giá trị của nút đó, và mọi giá trị trong cây con phải đều lớn hơn hẳn giá trị của nút đó.

- **Đầu vào:** Con trỏ gốc `Node* root` của cây nhị phân.
- **Đầu ra:** `true` nếu là BST hợp lệ, `false` nếu không.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một lỗi phổ biến là chỉ kiểm tra `left->data < root->data < right->data` tại từng nút, điều này sai nếu một nút ở cây con phải lại nhỏ hơn tổ tiên phía trên.

Cách tiếp cận đúng và tối ưu là truyền **khoảng giá trị hợp lệ `(minVal, maxVal)`** xuống đệ quy cho từng nút:
- Cây con trái có khoảng hợp lệ là `(minVal, node->data)`.
- Cây con phải có khoảng hợp lệ là `(node->data, maxVal)`.
- Sử dụng kiểu `long long` với biên ban đầu `[LLONG_MIN, LLONG_MAX]` để xử lý chính xác ngay cả khi nút có giá trị biên `INT_MIN` hoặc `INT_MAX`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Gọi hàm đệ quy `isBSTHelper(root, LLONG_MIN, LLONG_MAX)`.
2. **Bước 2:** Nếu `node == nullptr`, trả về `true` (cây rỗng là BST hợp lệ).
3. **Bước 3:** Ép `node->data` sang `long long val`. Nếu `val <= minVal` hoặc `val >= maxVal`, trả về `false`.
4. **Bước 4:** Kiểm tra đệ quy `isBSTHelper(node->left, minVal, val) && isBSTHelper(node->right, val, maxVal)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút được thăm đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy, với $H$ là chiều cao của cây ($O(\log N)$ nếu cân bằng, $O(N)$ trong trường hợp cây suy biến).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Preorder) | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST hợp lệ gồm số âm và dương | `[10, -5, -10, 0, 20, 15, 30]` | `true` |
| 2 | Vi phạm ràng buộc tổ tiên (`5` ở nhánh phải của `20`) | `[20, 10, 30, 5, 40]` | `false` |
| 3 | Cây rỗng | `[]` | `true` |
| 4 | Giá trị biên `INT_MIN` và `INT_MAX` | `[INT_MAX, INT_MIN]` | `true` |
| 5 | Vi phạm trùng khóa (`10` là con trái của `10`) | `[10, 10]` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

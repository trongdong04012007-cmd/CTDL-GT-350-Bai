# Bài 295: Convert normal binary tree to Left-child right-sibling binary tree (Chuyển cây nhị phân thường sang biểu diễn Con trái - Anh em phải)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_295_convert_normal_binary_tree_to_left_child_right_sibling_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân thông thường trong đó mỗi nút có hai con trỏ `left` (con trái) và `right` (con phải). Yêu cầu chuyển đổi trực tiếp cây này (in-place) sang biểu diễn **Left-Child Right-Sibling (LCRS)**:
- Con trỏ `left` của mỗi nút trỏ tới **con đầu tiên** (first child) của nút đó (ưu tiên con trái cũ; nếu không có con trái cũ thì lấy con phải cũ).
- Con trỏ `right` của mỗi nút trỏ tới **anh em kế tiếp** (next sibling) ở cùng mức trong cây ban đầu.

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân thông thường.  
**Đầu ra (Output):** Cây đã được chuyển đổi tại chỗ sang cấu trúc LCRS.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cấu trúc nút cây nhị phân `Node` gồm trường giá trị `val` và hai con trỏ `left`, `right`.
- **Ý tưởng giải thuật (Đệ quy Post-order):**
  - Nếu chuyển đổi xong cây con trái và cây con phải trước, khi quay lui về nút `root`, con trỏ `root->left->right` chắc chắn đang là `nullptr` (vì `root->left` là gốc của cây con đã chuyển đổi và chưa có anh em).
  - Nếu `root->left == nullptr`, ta đưa `root->right` lên làm con đầu tiên: `root->left = root->right`.
  - Nếu `root->left != nullptr`, ta nối `root->right` thành anh em kế tiếp của `root->left`: `root->left->right = root->right`.
  - Cuối cùng gán `root->right = nullptr` vì nút gốc của một cây con chưa nối với anh em bên ngoài.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu `root == nullptr`, kết thúc ngay.
2. **Bước 2 (Đệ quy xuống cây con):** Gọi đệ quy `convertToLCRS(root->left)` và `convertToLCRS(root->right)` để chuẩn hóa hai nhánh con trước.
3. **Bước 3 (Liên kết con đầu tiên và anh em kế tiếp):**
   - Nếu `root->left == nullptr`, gán `root->left = root->right`.
   - Ngược lại, gán `root->left->right = root->right`.
4. **Bước 4 (Ngắt liên kết phải cũ):** Gán `root->right = nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút trong cây, vì mỗi nút được thăm đúng một lần và thực hiện số phép gán con trỏ hằng số $\mathcal{O}(1)$.
- **Độ phức tạp không gian:** $\mathcal{O}(h)$ cho ngăn xếp lời gọi đệ quy, với $h$ là chiều cao của cây ($\mathcal{O}(\log n)$ với cây cân bằng, $\mathcal{O}(n)$ trong trường hợp cây suy biến lệch).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 3 mức | `[1, 2, 3, 4, 5, 6, 7]` | Preorder LCRS `[1, 2, 4, 5, 3, 6, 7]`; `1->L=2, 2->R=3, 2->L=4, 4->R=5, 3->L=6, 6->R=7` |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[10]` | Cây rỗng giữ `nullptr`; nút `10` có `L: null, R: null` |
| 3 | Cây khuyết con trái / lệch | `1->R=2(L=3)` và `1(L=2(R=4), R=3)` | Cây A: `1->L=2->L=3`; Cây B: preorder `[1, 2, 4, 3]`, `2->L=4, 2->R=3` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

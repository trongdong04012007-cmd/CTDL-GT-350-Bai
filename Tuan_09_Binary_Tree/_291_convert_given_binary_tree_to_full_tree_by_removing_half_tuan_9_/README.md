# Bài 291: Convert given binary tree to full tree by removing half nodes (Chuyển cây nhị phân thành cây đầy đủ bằng cách loại bỏ các nút bán phần)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_291_convert_given_binary_tree_to_full_tree_by_removing_half_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân. Một **nút bán phần (half node)** là nút chỉ có đúng 1 nút con (hoặc chỉ có con trái, hoặc chỉ có con phải). Một **cây nhị phân đầy đủ (full binary tree)** là cây mà mọi nút đều có 0 hoặc 2 nút con. Hãy loại bỏ tất cả các nút bán phần để chuyển cây ban đầu thành cây nhị phân đầy đủ.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Con trỏ nút gốc mới của cây sau khi đã xóa và nối lại các nút bán phần.

## 2. Ý tưởng & Cấu trúc dữ liệu
Áp dụng phép duyệt hậu tự (**Postorder Traversal**): xử lý các cây con trước rồi mới quyết định giữ hay xóa nút hiện tại.
- Nếu một nút là nút lá (0 con) hoặc có đủ 2 con $\rightarrow$ giữ nguyên nút đó.
- Nếu một nút chỉ có 1 con (trái hoặc phải) $\rightarrow$ giải phóng nút hiện tại và trả về con trỏ tới nút con duy nhất đó cho nút cha phía trên nối trực tiếp vào.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `nullptr`.
2. **Bước 2:** Gọi đệ quy chuẩn hóa cây con trái và phải: `root->left = removeHalfNodes(root->left)` và `root->right = removeHalfNodes(root->right)`.
3. **Bước 3:** Nếu `root->left == nullptr && root->right == nullptr` (nút lá), trả về `root`.
4. **Bước 4:** Nếu `root->left == nullptr` (chỉ có con phải), lưu `newRoot = root->right`, giải phóng `root`, và trả về `newRoot`.
5. **Bước 5:** Nếu `root->right == nullptr` (chỉ có con trái), lưu `newRoot = root->left`, giải phóng `root`, và trả về `newRoot`.
6. **Bước 6:** Trường hợp có đủ 2 con, trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây ban đầu, vì mỗi nút được thăm và xử lý đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây cho ngăn xếp đệ quy (trung bình $O(\log N)$, xấu nhất $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Cây có nhiều nút bán phần ở hai nhánh | `[0, 1, 2, 3, null, null, 4, 5, null, 6, 7]` | `[5, 0, 6, 4, 7]` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[10]` | `[]` và `[10]` |
| 3 | Chuỗi nút bán phần nối tiếp tới 1 nút lá | `1 -> L:2 -> R:3 -> L:4` | `[4]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

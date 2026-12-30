# Bài 179: Invert given Binary Tree | Recursive and Iterative solution (Đảo ngược cây nhị phân | Giải thuật đệ quy và không đệ quy)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Binary Tree, Queue, Stack)
- **Thư mục:** `_179_invert_given_binary_tree_recursive_and_iterative_soluti_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân gốc `root`. Hãy **đảo ngược (lấy ảnh gương - invert/mirror)** cây nhị phân đó bằng cách hoán đổi cây con trái và cây con phải của mọi nút trong cây.
- **Đầu vào (Input):** Con trỏ gốc `TreeNode* root` của cây nhị phân ban đầu.
- **Đầu ra (Output):** Con trỏ gốc `TreeNode*` của cây sau khi đảo ngược, được cài đặt theo 3 cách: **Đệ quy (Recursive)**, **Không đệ quy dùng Stack (DFS)**, và **Không đệ quy dùng Queue (BFS)**.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để đảo ngược toàn bộ cây nhị phân, tại mỗi nút khác rỗng, ta chỉ cần hoán đổi hai con trỏ `left` và `right` của nút đó (`std::swap(curr->left, curr->right)`), rồi tiếp tục áp dụng thao tác tương tự cho hai cây con:
- **Đệ quy:** Gọi đệ quy đảo ngược lần lượt `root->left` và `root->right`.
- **Dùng `std::stack<TreeNode*>` (DFS lặp):** Đẩy `root` vào stack; mỗi lần lấy một nút ra, hoán đổi `left`/`right` rồi đẩy các con khác rỗng vào stack.
- **Dùng `std::queue<TreeNode*>` (BFS lặp):** Đẩy `root` vào queue; mỗi lần lấy một nút ở đầu hàng đợi ra, hoán đổi `left`/`right` rồi đẩy các con khác rỗng vào cuối hàng đợi.

## 3. Các bước thực hiện giải thuật
**Phương pháp không đệ quy dùng Stack (`invertIterativeStack`) / Queue (`invertIterativeQueue`):**
1. Nếu `root == nullptr`, trả về `nullptr`.
2. Khởi tạo cấu trúc chứa (`std::stack` hoặc `std::queue`) và đưa `root` vào.
3. Lặp khi cấu trúc chứa chưa rỗng:
   - Lấy nút `curr` ở đỉnh stack (hoặc đầu queue) và xóa khỏi cấu trúc.
   - Hoán đổi hai con của `curr`: `std::swap(curr->left, curr->right)`.
   - Nếu `curr->left != nullptr`, đưa `curr->left` vào cấu trúc.
   - Nếu `curr->right != nullptr`, đưa `curr->right` vào cấu trúc.
4. Trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ cho cả 3 phương pháp, với $N$ là số nút trong cây, vì mỗi nút được duyệt và hoán đổi con đúng 1 lần.
- **Độ phức tạp không gian:**
  - Đệ quy và Stack (DFS): $O(H)$ với $H$ là chiều cao cây ($O(N)$ trong trường hợp xấu nhất cây suy biến).
  - Queue (BFS): $O(W)$ với $W$ là độ rộng lớn nhất của một tầng trên cây (tối đa $\approx N/2$ ở tầng lá đối với cây đầy đủ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Preorder) | Output mong đợi (Preorder) |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 3 tầng | `[1, 2, 4, 5, 3, 6, 7]` | `[1, 3, 7, 6, 2, 5, 4]` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[10]` | `[]` và `[10]` |
| 3 | Cây bất đối xứng chứa số âm | `[0, -1, -3, 2, 4]` | `[0, 2, 4, -1, -3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

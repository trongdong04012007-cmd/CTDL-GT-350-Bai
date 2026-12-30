# Bài 180: Print leaf to root path for every leaf node in a binary tree (In đường đi từ mỗi nút lá đến nút gốc trong cây nhị phân)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Binary Tree, Stack)
- **Thư mục:** `_180_print_leaf_to_root_path_for_every_leaf_node_in_a_binary_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân gốc `root`. Hãy tìm và in ra tất cả các đường đi bắt đầu từ **mỗi nút lá (leaf node)** ngược lên đến **nút gốc (root)**. Nút lá là nút không có cả con trái lẫn con phải (`left == nullptr && right == nullptr`).
- **Đầu vào (Input):** Con trỏ gốc `TreeNode* root` của cây nhị phân.
- **Đầu ra (Output):** Danh sách `std::vector<std::vector<int>>`, trong đó mỗi phần tử là một dãy giá trị từ nút lá lên đến nút gốc (theo thứ tự các nút lá từ trái sang phải).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng giải thuật **duyệt sâu không đệ quy (Iterative DFS)** bằng `std::stack<TreeNode*>` kết hợp với bảng băm `std::unordered_map<TreeNode*, TreeNode*> parent` để ghi nhớ nút cha của từng nút trong quá trình duyệt:
- Khi đẩy một nút con (`left` hoặc `right`) vào stack, ta lưu `parent[child] = curr`.
- Để các nút lá được xử lý theo thứ tự chuẩn từ trái sang phải, ta đẩy nhánh phải (`right`) vào stack trước và nhánh trái (`left`) vào sau.
- Mỗi khi gặp một nút lá, chỉ cần lần ngược con trỏ `parent` từ nút lá về `nullptr` (cha của gốc) để thu được chính xác đường đi từ lá đến gốc.

## 3. Các bước thực hiện giải thuật
1. Nếu `root == nullptr`, trả về danh sách rỗng.
2. Khởi tạo `std::stack<TreeNode*> st`, `std::unordered_map<TreeNode*, TreeNode*> parent`. Đẩy `root` vào `st` và đặt `parent[root] = nullptr`.
3. Lặp khi `st` chưa rỗng:
   - Lấy nút `curr = st.top()`, xóa khỏi `st`.
   - Nếu `curr->left == nullptr && curr->right == nullptr` (là nút lá):
     - Khởi tạo mảng `path`, gán `node = curr`.
     - Trong khi `node != nullptr`: thêm `node->val` vào `path` và cập nhật `node = parent[node]`.
     - Thêm `path` vào danh sách kết quả `paths`.
   - Nếu `curr->right != nullptr`: gán `parent[curr->right] = curr` và đẩy `curr->right` vào `st`.
   - Nếu `curr->left != nullptr`: gán `parent[curr->left] = curr` và đẩy `curr->left` vào `st`.
4. Trả về `paths`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \cdot H)$ trong trường hợp tổng quát (với $N$ là số nút, $H$ là chiều cao cây), do mỗi nút được duyệt $O(1)$ lần và việc truy ngược đường đi cho tối đa $O(N)$ nút lá tốn tối đa $O(H)$ bước mỗi lá (ví dụ trên cây cân bằng là $O(N \log N)$).
- **Độ phức tạp không gian:** $O(N)$ để lưu bảng băm `parent` cho tối đa $N$ nút và tối đa $O(H)$ cho `std::stack` (chưa tính không gian đầu ra `paths`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân có 5 nút lá | Cây `[1..9]` | `[[4, 2, 1], [5, 2, 1], [8, 6, 3, 1], [9, 6, 3, 1], [7, 3, 1]]` |
| 2 | Cây rỗng và cây 1 nút (trường hợp biên) | `[]` và `[7]` | `[]` và `[[7]]` |
| 3 | Cây suy biến chứa số âm và trùng lặp | `-1 -> L:-1 -> R:5` | `[[5, -1, -1]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

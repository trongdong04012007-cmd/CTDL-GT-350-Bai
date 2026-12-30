# Bài 178: Find ancestors of given node in a Binary Tree (Tìm tất cả tổ tiên của một nút cho trước trong cây nhị phân)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Binary Tree, Stack)
- **Thư mục:** `_178_find_ancestors_of_given_node_in_a_binary_tree_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân gốc `root` và một giá trị nguyên `target`. Hãy tìm tất cả các nút **tổ tiên (ancestors)** của nút có giá trị bằng `target` (không bao gồm chính nút `target`), theo thứ tự từ nút cha trực tiếp đi ngược lên đến nút gốc.
- **Đầu vào (Input):** Con trỏ gốc `TreeNode* root` và số nguyên `target`.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa giá trị các nút tổ tiên (trả về mảng rỗng nếu `target` là nút gốc, cây rỗng, hoặc `target` không tồn tại trong cây).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phương pháp đệ quy (Backtracking):** Duyệt cây tìm `target`. Khi chạm đến nút có `val == target`, trả về `true`. Trong quá trình quay lui (unwinding call stack), nếu nhánh trái hoặc nhánh phải trả về `true`, nút hiện tại chính là một tổ tiên của `target` nên được thêm vào danh sách kết quả.
- **Phương pháp không đệ quy dùng Stack:** Duyệt cây theo thứ tự Postorder bằng `std::stack<TreeNode*>` (với con trỏ `lastVisited`). Tại thời điểm phát hiện nút `curr->val == target`, toàn bộ các nút đang nằm trong ngăn xếp `st` từ đỉnh xuống đáy chính xác là đường đi từ cha trực tiếp lên tới nút gốc!

## 3. Các bước thực hiện giải thuật
**Phương pháp dùng Stack (`findAncestorsIterative`):**
1. Nếu `root == nullptr`, trả về mảng rỗng.
2. Khởi tạo `st` rỗng, `curr = root`, `lastVisited = nullptr`.
3. Lặp khi `curr != nullptr` hoặc `!st.empty()`:
   - Nếu `curr != nullptr`:
     - Kiểm tra nếu `curr->val == target`: lần lượt pop toàn bộ các phần tử trong `st` đưa vào mảng `ancestors` và trả về kết quả ngay lập tức.
     - Ngược lại, đẩy `curr` vào `st` và đi tiếp sang trái `curr = curr->left`.
   - Nếu `curr == nullptr`:
     - Xem `peekNode = st.top()`. Nếu có nhánh phải chưa thăm (`lastVisited != peekNode->right`), chuyển `curr = peekNode->right`.
     - Ngược lại, cập nhật `lastVisited = peekNode` và pop `peekNode` khỏi `st`.
4. Nếu kết thúc vòng lặp mà không tìm thấy `target`, trả về mảng rỗng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số lượng nút của cây, vì trong trường hợp xấu nhất thuật toán duyệt qua tất cả các nút một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây dùng cho Stack (tối đa $O(N)$ với cây suy biến, $O(\log N)$ với cây cân bằng).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nút nằm sâu trong cây tổng quát | Cây `[1..8]`, `target = 8` | `[6, 3, 1]` |
| 2 | Trường hợp biên: `target` là gốc hoặc cây rỗng | `target = 1` (gốc) và cây `[]` (`target = 5`) | `[]` và `[]` |
| 3 | Cây có số âm và trường hợp không tìm thấy | Cây âm `[-1,-2,-3,-4]`, `target = -4` và `target = 99` | `[-2, -1]` và `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

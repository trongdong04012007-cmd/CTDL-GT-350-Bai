# Bài 272: Print Bottom View of Binary Tree (In hình chiếu đáy của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_272_print_bottom_view_of_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy in ra hình chiếu nhìn từ đáy (Bottom View) của cây theo thứ tự từ trái sang phải. Một nút thuộc hình chiếu đáy nếu nó là nút nằm ở tầng sâu nhất tại khoảng cách ngang (Horizontal Distance - HD) của mình. Nếu có nhiều nút cùng độ sâu và cùng HD, nút nằm bên phải hơn (được duyệt sau theo BFS) sẽ che khuất nút bên trái.
- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng các giá trị nút tạo thành hình chiếu đáy từ trái sang phải.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta quy ước gốc `root` có khoảng cách ngang `hd = 0`. Khi đi xuống con trái thì `hd - 1`, đi xuống con phải thì `hd + 1`.
- Sử dụng thuật toán **Duyệt theo chiều rộng (BFS)** kết hợp hàng đợi `std::queue<std::pair<TreeNode*, int>>` để duyệt từng tầng từ trên xuống dưới, từ trái sang phải.
- Dùng `std::map<int, int> hdMap` ánh xạ từ `hd` đến giá trị nút. Vì `std::map` tự động sắp xếp khóa tăng dần nên các phần tử cuối cùng sẽ tự động sắp xếp từ trái sang phải, đồng thời việc ghi đè `hdMap[hd] = node->val` đảm bảo nút sâu nhất (hoặc bên phải nhất nếu cùng tầng) luôn được giữ lại.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `root == nullptr`, trả về danh sách rỗng.
- **Bước 2:** Khởi tạo `std::map<int, int> hdMap` và hàng đợi `q`, đưa cặp `(root, 0)` vào hàng đợi.
- **Bước 3:** Trong khi hàng đợi `q` chưa rỗng:
  - Lấy cặp `(node, hd)` ở đầu hàng đợi.
  - Cập nhật `hdMap[hd] = node->val`.
  - Nếu `node->left != nullptr`, đưa `(node->left, hd - 1)` vào `q`.
  - Nếu `node->right != nullptr`, đưa `(node->right, hd + 1)` vào `q`.
- **Bước 4:** Duyệt qua `hdMap` theo thứ tự khóa `hd` tăng dần và đưa tất cả các giá trị vào mảng kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log W)$, trong đó $N$ là số nút của cây và $W$ là độ rộng theo phương ngang của cây (số giá trị `hd` phân biệt, $W \le N$). Mỗi thao tác chèn/cập nhật trên `std::map` tốn $O(\log W)$.
- **Độ phức tạp không gian:** $O(N)$ cho hàng đợi BFS và bảng ánh xạ `hdMap`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân có các nút trùng khoảng cách ngang | Cây `[1, 2, 3, null, 4, 5, 6, null, null, null, 7, null, 8]` | `[2, 5, 7, 6, 8]` |
| 2 | Cây nhiều tầng có ghi đè ở mức sâu hơn | Cây `[20, 8, 22, 5, 3, 4, 25, null, null, 10, 14]` | `[5, 10, 4, 14, 25]` |
| 3 | Trường hợp biên: cây rỗng và cây 1 nút | `[]` và `[42]` | `[]` và `[42]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

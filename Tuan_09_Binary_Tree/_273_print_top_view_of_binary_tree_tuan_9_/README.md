# Bài 273: Print Top View of Binary Tree (In hình chiếu đỉnh của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_273_print_top_view_of_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy in ra hình chiếu nhìn từ trên xuống (Top View) của cây theo thứ tự từ trái sang phải. Một nút thuộc hình chiếu đỉnh nếu nó là nút đầu tiên (ở độ sâu nhỏ nhất) xuất hiện tại khoảng cách ngang (Horizontal Distance - HD) của mình khi nhìn thẳng từ trên xuống.
- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng các giá trị nút tạo thành hình chiếu đỉnh từ trái sang phải.

## 2. Ý tưởng & Cấu trúc dữ liệu
Quy ước gốc `root` có `hd = 0`; con trái có `hd - 1`; con phải có `hd + 1`.
- Ta dùng **BFS (Level-order traversal)** bằng hàng đợi `std::queue<std::pair<TreeNode*, int>>` để đảm bảo luôn gặp các nút ở tầng nông hơn trước các nút ở tầng sâu hơn.
- Kết hợp với `std::map<int, int> hdMap` lưu `(hd -> val)`. Khác với Bottom View (luôn ghi đè), ở Top View ta **chỉ chèn vào `hdMap` nếu khóa `hd` chưa tồn tại**, đồng thời `std::map` giúp duy trì thứ tự khóa từ trái sang phải.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `root == nullptr`, trả về mảng kết quả rỗng.
- **Bước 2:** Khởi tạo `hdMap` và đưa cặp `(root, 0)` vào hàng đợi `q`.
- **Bước 3:** Lặp khi `q` chưa rỗng:
  - Lấy cặp `(node, hd)` ở đầu hàng đợi.
  - Nếu `hd` chưa có trong `hdMap`, gán `hdMap[hd] = node->val`.
  - Nếu có con trái, đẩy `(node->left, hd - 1)` vào `q`.
  - Nếu có con phải, đẩy `(node->right, hd + 1)` vào `q`.
- **Bước 4:** Duyệt `hdMap` theo khóa tăng dần để thu được dãy giá trị Top View từ trái sang phải.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log W)$, với $N$ là tổng số nút và $W$ là số khoảng cách ngang phân biệt ($W \le N$).
- **Độ phức tạp không gian:** $O(N)$ cho hàng đợi BFS và bảng `hdMap`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân có các nút bị che khuất phía dưới | Cây `[1, 2, 3, null, 4, 5, 6, null, null, null, 7]` | `[2, 1, 3, 6]` |
| 2 | Nhánh sâu rẽ trái vươn ra ngoài tầm che của gốc | Cây `[1, null, 2, 3, null, 4, null, 5]` | `[5, 4, 1, 2]` |
| 3 | Trường hợp biên: cây rỗng và cây 1 nút giá trị âm | `[]` và `[-15]` | `[]` và `[-15]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 287: Print nodes in vertical order of a given Binary Tree (Vertical Traversal) (Duyệt cây nhị phân theo chiều dọc)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_287_print_nodes_in_vertical_order_of_a_given_binary_tree_ve_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân bất kỳ. Hãy in ra các nút của cây theo thứ tự chiều dọc (Vertical Order Traversal), từ cột ngoài cùng bên trái sang cột ngoài cùng bên phải.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Danh sách các cột theo thứ tự khoảng cách ngang tăng dần; trong cùng một cột, các nút được liệt kê từ trên xuống dưới (theo mức) và từ trái sang phải nếu ở cùng một mức.

## 2. Ý tưởng & Cấu trúc dữ liệu
Mỗi nút được gán một **khoảng cách ngang (Horizontal Distance - `hd`)** so với nút gốc:
- Nút gốc có `hd = 0`.
- Con trái có `hd - 1`, con phải có `hd + 1`.

Cấu trúc dữ liệu sử dụng:
- **`std::queue<std::pair<Node*, int>>`:** Thực hiện duyệt theo chiều rộng (BFS) để đảm bảo các nút có cùng `hd` luôn được thăm theo thứ tự từ trên xuống dưới.
- **`std::map<int, std::vector<int>>`:** Gom nhóm các giá trị nút theo khóa `hd` và tự động sắp xếp các cột theo thứ tự tăng dần từ trái sang phải.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `root == nullptr` thì trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo hàng đợi `q` và đưa cặp `(root, 0)` vào hàng đợi; khởi tạo `std::map<int, std::vector<int>> columns`.
3. **Bước 3:** Trong khi hàng đợi chưa rỗng, lấy phần tử đầu `(curr, hd)` ra khỏi `q` và thêm `curr->data` vào `columns[hd]`.
4. **Bước 4:** Nếu `curr->left != nullptr`, đẩy `(curr->left, hd - 1)` vào `q`. Nếu `curr->right != nullptr`, đẩy `(curr->right, hd + 1)` vào `q`.
5. **Bước 5:** Duyệt `columns` từ đầu đến cuối để thu được các cột kết quả theo thứ tự từ trái sang phải.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log W)$ với $N$ là số nút và $W$ là bề rộng (số cột `hd` phân biệt) của cây, do mỗi thao tác chèn vào `std::map` tốn $O(\log W)$.
- **Độ phức tạp không gian:** $O(N)$ để lưu trữ các nút trong hàng đợi BFS và bảng ánh xạ `columns`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây chuẩn nhiều nhánh giao nhau cùng cột | `[1, 2, 3, null, null, 5, 6, 7, 8]` | `[[2, 7], [1, 5], [3, 8], [6]]` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[42]` | `[]` và `[[42]]` |
| 3 | Cây chứa giá trị âm và trùng lặp | `[-1, -2, 4, -3, -2, 0]` | `[[-3], [-2], [-1, -2, 0], [4]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

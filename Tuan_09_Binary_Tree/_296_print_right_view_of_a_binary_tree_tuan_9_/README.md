# Bài 296: Print Right View of a Binary Tree (In góc nhìn bên phải của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_296_print_right_view_of_a_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy in ra tập hợp các nút có thể nhìn thấy khi quan sát cây từ phía bên phải, theo thứ tự từ trên xuống dưới (từ mức gốc tới mức sâu nhất). Nói cách khác, ở mỗi mức (level) của cây, ta cần lấy nút nằm ngoài cùng bên phải tại mức đó.

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.  
**Đầu ra (Output):** Danh sách giá trị các nút thuộc góc nhìn bên phải theo thứ tự từ trên xuống dưới.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Hàng đợi (`std::queue<const Node*>`) để thực hiện duyệt theo chiều rộng (BFS - Level Order Traversal).
- **Ý tưởng giải thuật:**
  - Tại mỗi mức, kích thước hiện tại của hàng đợi `levelSize` chính là tổng số nút ở mức đó.
  - Khi duyệt lần lượt từ trái sang phải `levelSize` nút này, nút cuối cùng (`i == levelSize - 1`) chính là nút nằm ngoài cùng bên phải của mức hiện tại, bất kể nó thuộc nhánh phải hay nhánh trái sâu hơn của cây.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về danh sách rỗng.
2. **Bước 2:** Đẩy `root` vào hàng đợi `q`.
3. **Bước 3:** Lặp khi `q` chưa rỗng:
   - Lưu `levelSize = q.size()`.
   - Duyệt `i` từ `0` đến `levelSize - 1`:
     - Lấy nút `curr` ở đầu hàng đợi và xóa khỏi `q`.
     - Nếu `i + 1 == levelSize`, thêm `curr->val` vào kết quả `view`.
     - Đẩy `curr->left` (nếu có) rồi `curr->right` (nếu có) vào `q`.
4. **Bước 4:** Trả về danh sách `view`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút của cây, do mỗi nút vào và ra hàng đợi đúng một lần.
- **Độ phức tạp không gian:** $\mathcal{O}(w)$ với $w$ là chiều rộng lớn nhất của cây (tối đa $\mathcal{O}(n)$ ở mức lá của cây đầy đủ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhánh trái sâu hơn nhánh phải | `[1, 2, 3, 4, 5, null, null, 6]` | `[1, 3, 5, 6]` |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[42]` | `[]` và `[42]` |
| 3 | Cây lệch có giá trị âm, trùng lặp | `[-1, L:-2(L:-2(R:-5))]` | `[-1, -2, -2, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

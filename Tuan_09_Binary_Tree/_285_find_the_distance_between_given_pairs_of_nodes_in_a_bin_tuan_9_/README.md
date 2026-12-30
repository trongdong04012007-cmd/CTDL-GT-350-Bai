# Bài 285: Find the distance between given pairs of nodes in a binary tree (Tìm khoảng cách giữa hai nút trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_285_find_the_distance_between_given_pairs_of_nodes_in_a_bin_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân (với các giá trị nút phân biệt) và hai giá trị nút `n1`, `n2`. Hãy tính **khoảng cách** (số cạnh trên đường đi ngắn nhất) giữa nút `n1` và nút `n2` trong cây. Nếu một trong hai nút không có mặt trong cây, trả về `-1`.

- **Input:** Con trỏ nút gốc `root` và hai số nguyên `n1`, `n2`.
- **Output:** Số nguyên biểu diễn số cạnh nối giữa `n1` và `n2`, hoặc `-1` nếu không tìm thấy đủ cả hai nút.

## 2. Ý tưởng & Cấu trúc dữ liệu
Đường đi ngắn nhất giữa hai nút bất kỳ `n1` và `n2` trong cây nhị phân luôn đi qua **tổ tiên chung gần nhất (LCA)** của chúng. Do đó:
$$\text{dist}(n_1, n_2) = \text{dist}(\text{LCA}, n_1) + \text{dist}(\text{LCA}, n_2)$$
Ta có thể giải quyết bài toán bằng hai bước gọn gàng:
1. Tìm `LCA(n1, n2)` bằng một lần duyệt DFS hậu thứ tự đồng thời kiểm tra `found1` và `found2` để đảm bảo cả hai nút đều tồn tại trong cây.
2. Tính khoảng cách (độ sâu tương đối) từ `LCA` tới `n1` và từ `LCA` tới `n2`, rồi cộng lại.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Gọi `findLCAHelper(root, n1, n2, found1, found2)` để tìm nút `lca` và xác nhận sự tồn tại của cả `n1`, `n2`.
- **Bước 2:** Nếu `!found1 || !found2 || lca == nullptr`, trả về `-1`.
- **Bước 3:** Gọi `findLevel(lca, n1, 0)` để tính số cạnh `d1` từ `lca` xuống `n1`.
- **Bước 4:** Gọi `findLevel(lca, n2, 0)` để tính số cạnh `d2` từ `lca` xuống `n2`.
- **Bước 5:** Trả về tổng `d1 + d2`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của cây (1 lần duyệt tìm LCA và 2 lần duyệt trong cây con tại LCA để tính khoảng cách, mỗi bước đều không vượt quá $O(n)$).
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của cây do ngăn xếp gọi đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: các cặp nút khác nhánh và cùng nhánh | Cây 8 nút; `dist(4,8)`, `dist(3,8)`, `dist(4,5)` | `5`, `2`, `2` |
| 2 | Biên: cây rỗng, trùng nút, nút không tồn tại | `empty(1,2)`, `single(10,10)`, `missing(4,99)` | `-1`, `0`, `-1` |
| 3 | Đặc biệt: cây lệch chứa các giá trị âm | Cây `-100 -> -50 -> -25 -> -10`, tìm `dist(-100, -10)` | `3` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

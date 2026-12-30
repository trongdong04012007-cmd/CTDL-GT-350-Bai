# Bài 196: Find next node in same level for given node in a binary tree (Tìm nút kế tiếp cùng tầng trong cây nhị phân)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_196_find_next_node_in_same_level_for_given_node_in_a_binary_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root` và một giá trị nút mục tiêu `targetVal`. Hãy tìm **nút nằm ngay bên phải** của nút đó trên **cùng một tầng** (có thể là anh em ruột hoặc anh em họ ở nhánh khác). Nếu nút mục tiêu là nút phải nhất của tầng đó, hoặc cây rỗng, hoặc không tồn tại giá trị cần tìm, trả về `nullptr`.

- **Đầu vào (Input):** Con trỏ gốc `root` và số nguyên `targetVal`.
- **Đầu ra (Output):** Con trỏ `Node*` tới nút kế tiếp bên phải trên cùng tầng, hoặc `nullptr`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta dùng **hàng đợi (`std::queue<Node*>`)** để duyệt cây theo từng tầng (BFS).
- Tại mỗi tầng có `sz` nút, các nút của tầng đó nằm liên tiếp nhau ở đầu hàng đợi từ trái sang phải.
- Khi lấy nút thứ `i` ra và thấy `curr->val == targetVal`:
  - Nếu `i + 1 < sz`, phần tử đang đứng ngay đầu hàng đợi (`q.front()`) chắc chắn thuộc cùng tầng hiện tại và là nút nằm ngay bên phải `curr`.
  - Ngược lại (`i == sz - 1`), `curr` đã là nút cuối cùng của tầng đó nên trả về `nullptr`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `nullptr`.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy số nút ở tầng hiện tại: `sz = q.size()`.
   - Lặp `i` từ `0` đến `sz - 1`:
     - Lấy `curr = q.front()`, xóa khỏi `q`.
     - Nếu `curr->val == targetVal`: trả về `q.front()` nếu `i + 1 < sz`, ngược lại trả về `nullptr`.
     - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `q`.
     - Nếu `curr->right != nullptr`, đẩy `curr->right` vào `q`.
4. **Bước 4:** Nếu duyệt hết cây không tìm thấy `targetVal`, trả về `nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Trong trường hợp tệ nhất ta duyệt qua toàn bộ $n$ nút.
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi chứa tối đa các nút trên một tầng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1a | Nút kế tiếp là anh em họ (khác nhánh cha) | Cây `[1,2,3,4,null,null,6,7,null,8]`, `target = 4` | Nút `6` |
| 1b | Nút kế tiếp ở tầng sâu hơn | Cùng cây trên, `target = 7` | Nút `8` |
| 1c | Nút ở vị trí phải nhất của tầng | Cùng cây trên, `target = 6` | `nullptr` |
| 2 | Cây rỗng, cây 1 nút, không tìm thấy | `[]` hoặc `[10]`, `target = 10` / `99` | `nullptr` |
| 3 | Cây có giá trị âm, anh em ruột liền kề | Cây `[0,-5,-2,-9,-1]`, `target = -9` | Nút `-1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

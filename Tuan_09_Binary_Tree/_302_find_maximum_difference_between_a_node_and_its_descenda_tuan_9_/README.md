# Bài 302: Find Maximum Difference Between a Node and its Descendants in a Binary Tree (Tìm hiệu lớn nhất giữa một nút và hậu duệ của nó trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_302_find_maximum_difference_between_a_node_and_its_descenda_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy tìm giá trị lớn nhất của hiệu `(A->val - B->val)` trong đó `A` là một nút bất kỳ và `B` là một **hậu duệ thực sự** (descendant) của `A` (tức `B` nằm trong cây con trái hoặc cây con phải của `A`). Nếu cây có ít hơn 2 nút (không có cặp tổ tiên – hậu duệ nào), hàm trả về `INT_MIN`.

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.  
**Đầu ra (Output):** Số nguyên là hiệu lớn nhất `A->val - B->val`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cây nhị phân dùng con trỏ `Node` và ngăn xếp đệ quy theo thứ tự Post-order (Bottom-up DFS).
- **Ý tưởng giải thuật:**
  - Để tối đa hóa `root->val - descendant->val` tại một nút `root`, ta chỉ cần biết **giá trị nhỏ nhất** trong toàn bộ các hậu duệ của `root`.
  - Bằng duyệt Post-order, hàm đệ quy `minInSubtree(root, maxDiff)` trả về giá trị nhỏ nhất trong cây con gốc `root`, đồng thời cập nhật `maxDiff = max(maxDiff, root->val - minDescendant)` tại mọi nút không phải là lá.
  - Cách làm này xử lý đúng cả trường hợp mọi hiệu đều âm (ví dụ giá trị tăng dần từ gốc xuống lá).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `root == nullptr` hoặc `root` là nút lá duy nhất, trả về `INT_MIN`.
2. **Bước 2:** Khởi tạo `maxDiff = INT_MIN` và gọi `minInSubtree(root, maxDiff)`.
3. **Bước 3 (Trong hàm `minInSubtree`):**
   - Nếu `root == nullptr`, trả về `INT_MAX`.
   - Nếu `root` là nút lá, trả về `root->val` (không cập nhật `maxDiff` vì lá không có hậu duệ).
   - Gọi đệ quy lấy `minLeft` và `minRight`, đặt `minDescendant = min(minLeft, minRight)`.
4. **Bước 4:** Cập nhật `maxDiff = max(maxDiff, root->val - minDescendant)`.
5. **Bước 5:** Trả về `min(root->val, minDescendant)` cho nút cha ở mức trên.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút của cây, do mỗi nút được thăm đúng một lần trong quá trình duyệt Post-order.
- **Độ phức tạp không gian:** $\mathcal{O}(h)$ cho ngăn xếp lời gọi đệ quy, với $h$ là chiều cao của cây.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây tổng quát (cặp tốt nhất không qua gốc) | `[6, 3, 8, null, null, 2, 4, 1, 7]` | `7` (từ `8 - 1`) |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[15]` | `INT_MIN` |
| 3 | Cây tăng dần (hiệu âm) và cây chứa giá trị âm | `[1->2->5]` và `[5, -10, 3, -20]` | `-1` và `25` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

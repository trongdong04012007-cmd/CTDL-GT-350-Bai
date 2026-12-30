# Bài 318: Find a pair with given sum in a BST (Tìm cặp phần tử có tổng cho trước trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_318_find_a_pair_with_given_sum_in_a_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) gồm các khóa phân biệt và một số nguyên `target`. Hãy kiểm tra xem có tồn tại **hai nút khác nhau** trong BST sao cho tổng giá trị của chúng bằng `target` hay không, và trả về cặp giá trị đó nếu có.

- **Input:** Con trỏ gốc `root` của BST và số nguyên `target`.
- **Output:** `true` cùng cặp `(a, b)` thỏa `a + b == target` (với `a != b`), hoặc `false` nếu không tồn tại.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì trải phẳng toàn bộ BST ra mảng $O(n)$ bộ nhớ hay dùng bảng băm $O(n)$ bộ nhớ, ta mô phỏng **kỹ thuật hai con trỏ (Two Pointers)** trực tiếp trên BST bằng hai ngăn xếp `std::stack<Node*>`:
- `leftSt`: duyệt theo thứ tự **Inorder (LNR)** từ giá trị nhỏ nhất tăng dần.
- `rightSt`: duyệt theo thứ tự **Reverse Inorder (RNL)** từ giá trị lớn nhất giảm dần.

Nhờ đó ta chỉ lưu tối đa $O(h)$ con trỏ trên mỗi ngăn xếp tại mọi thời điểm.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `false`.
2. **Bước 2:** Đẩy sườn trái từ `root` vào `leftSt` (đỉnh là phần tử nhỏ nhất) và sườn phải từ `root` vào `rightSt` (đỉnh là phần tử lớn nhất).
3. **Bước 3:** Lặp khi cả hai ngăn xếp đều khác rỗng:
   - Lấy `l = leftSt.top()` và `r = rightSt.top()`.
   - Nếu `l == r` hoặc `l->data > r->data`, hai con trỏ đã gặp/vượt nhau → dừng vòng lặp và trả về `false`.
   - Tính `sum = (long long)l->data + r->data`:
     - Nếu `sum == target`: lưu `(l->data, r->data)` và trả về `true`.
     - Nếu `sum < target`: tăng con trỏ trái (bật `l` khỏi `leftSt` và đẩy sườn trái của `l->right`).
     - Nếu `sum > target`: giảm con trỏ phải (bật `r` khỏi `rightSt` và đẩy sườn phải của `r->left`).
4. **Bước 4:** Trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ vì mỗi nút được đẩy vào và bật ra khỏi mỗi ngăn xếp tối đa 1 lần.
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của BST ($O(\log n)$ khi cây cân bằng, tối ưu hơn cách dùng mảng phụ $O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST chuẩn có tồn tại cặp hợp lệ | BST `[15, 10, 20, 8, 12, 16, 25]`, `target = 28, 32` | `FOUND (8, 20)`, `FOUND (12, 20)` |
| 2 | Không tồn tại cặp, tránh tự ghép, cây rỗng, cây 1 nút | BST trên với `target = 100, 16`; rỗng `10`; `[10]` với `20` | `NOT FOUND` cho cả 4 trường hợp |
| 3 | BST chứa khóa âm và dương | BST `[-15, -20, -5, -10, 0, 5]`, `target = -15, -30, -50` | `FOUND (-20, 5)`, `FOUND (-20, -10)`, `NOT FOUND` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

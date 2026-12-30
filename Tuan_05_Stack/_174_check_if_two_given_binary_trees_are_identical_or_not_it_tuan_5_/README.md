# Bài 174: Check if two given binary trees are identical or not | Iterative & Recursive (Kiểm tra hai cây nhị phân có giống nhau hoàn toàn hay không — Đệ quy & Khử đệ quy)

- **Tuần:** Tuần 5 — Stack
- **Thư mục:** `_174_check_if_two_given_binary_trees_are_identical_or_not_it_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai cây nhị phân `x` và `y`. Hãy viết cả hai phiên bản **đệ quy (Recursive)** và **khử đệ quy (Iterative)** để kiểm tra xem hai cây có giống nhau hoàn toàn hay không (cùng cấu trúc và các node ở vị trí tương ứng có giá trị bằng nhau).

- **Đầu vào (Input):** Hai con trỏ gốc `x`, `y` của hai cây nhị phân.
- **Đầu ra (Output):** `true` nếu hai cây giống nhau hoàn toàn, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Phiên bản Đệ quy:** Hai cây `x` và `y` giống nhau khi:
  - Cả hai cùng rỗng (`nullptr`), hoặc
  - Cả hai cùng khác rỗng, giá trị `x->key == y->key`, cây con trái của `x` giống cây con trái của `y`, và cây con phải của `x` giống cây con phải của `y`.
- **Phiên bản Khử đệ quy:** Dùng cấu trúc dữ liệu **`std::stack<std::pair<const Node*, const Node*>>`** để lưu từng cặp node tương ứng cần so sánh. Nếu tại bất kỳ cặp nào giá trị khác nhau hoặc một bên có nhánh con mà bên kia không có, ta kết luận ngay `false`.

## 3. Các bước thực hiện giải thuật
### A. Phiên bản Đệ quy (`isIdenticalRecursive`)
1. **Bước 1:** Nếu cả `x` và `y` là `nullptr`, trả về `true`.
2. **Bước 2:** Nếu chỉ một trong hai là `nullptr`, trả về `false`.
3. **Bước 3:** Trả về `(x->key == y->key) && isIdenticalRecursive(x->left, y->left) && isIdenticalRecursive(x->right, y->right)`.

### B. Phiên bản Khử đệ quy (`isIdenticalIterative`)
1. **Bước 1:** Kiểm tra điều kiện biên: nếu cả hai cùng `nullptr` trả về `true`; nếu một bên `nullptr` trả về `false`.
2. **Bước 2:** Khởi tạo `std::stack<std::pair<const Node*, const Node*>> st` và đẩy cặp gốc `(x, y)` vào stack.
3. **Bước 3:** Lặp khi `!st.empty()`:
   - Lấy cặp `(n1, n2)` ở đỉnh stack và `pop`.
   - Nếu `n1->key != n2->key`, trả về `false`.
   - Kiểm tra cặp con trái `(n1->left, n2->left)`: nếu cả hai khác `nullptr` thì đẩy vào stack; nếu chỉ một bên khác `nullptr` thì trả về `false`.
   - Kiểm tra tương tự với cặp con phải `(n1->right, n2->right)`.
4. **Bước 4:** Nếu duyệt hết stack không phát hiện sai khác, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\min(N, M))$ với $N, M$ là số node của hai cây, vì mỗi cặp node tương ứng được kiểm tra tối đa một lần và dừng ngay khi phát hiện khác biệt.
- **Độ phức tạp không gian:** $O(\min(H_1, H_2))$ với $H_1, H_2$ là chiều cao của hai cây (cho call stack ở bản đệ quy hoặc `std::stack` ở bản khử đệ quy; tệ nhất là $O(N)$ khi cây bị lệch).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai cây có cùng cấu trúc và cùng giá trị | `T1 = [15, 10, 20, 8, 12]`, `T2 = [15, 10, 20, 8, 12]` | `true` |
| 2 | Cùng cấu trúc nhưng khác giá trị ở 1 node lá | `T1 = [15, 10, 20, 8, 12]`, `T2 = [15, 10, 20, 8, 99]` | `false` |
| 3 | Cả hai cây đều rỗng | `T1 = []`, `T2 = []` | `true` |
| 4 | Một cây rỗng, một cây khác rỗng | `T1 = [15, 10, 20, 8, 12]`, `T2 = []` | `false` |
| 5 | Cùng tập giá trị nhưng khác cấu trúc (lệch trái vs lệch phải) | `T1 = [1, L:2]`, `T2 = [1, R:2]` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

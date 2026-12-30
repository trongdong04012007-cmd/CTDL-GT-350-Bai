# Bài 282: Check if binary tree can be converted to another by doing any no. of swaps of left & right child (Kiểm tra hai cây nhị phân có thể chuyển đổi cho nhau bằng cách hoán đổi con trái/phải)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_282_check_if_binary_tree_can_be_converted_to_another_by_doi_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai cây nhị phân `X` và `Y`. Hãy kiểm tra xem cây `X` có thể biến đổi thành cây `Y` thông qua một số lượng bất kỳ phép hoán đổi con trái và con phải tại các nút của cây hay không (bài toán **Tree Isomorphism** có xét giá trị nút).

- **Input:** Hai con trỏ nút gốc `X` và `Y`.
- **Output:** `true` nếu có thể chuyển đổi `X` thành `Y`, ngược lại trả về `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Hai cây `X` và `Y` có thể chuyển đổi cho nhau bằng các phép hoán đổi con trái/phải khi và chỉ khi:
- Nếu cả `X` và `Y` đều rỗng (`nullptr`) → `true`.
- Nếu chỉ một cây rỗng hoặc `X->data != Y->data` → `false`.
- Nếu `X->data == Y->data`, tại nút gốc này chỉ có đúng 2 khả năng:
  1. **Không hoán đổi con ở gốc:** Cây con `X->left` chuyển đổi được thành `Y->left` **và** `X->right` chuyển đổi được thành `Y->right`.
  2. **Có hoán đổi con ở gốc:** Cây con `X->left` chuyển đổi được thành `Y->right` **và** `X->right` chuyển đổi được thành `Y->left`.

Nếu một trong hai khả năng trên đúng thì trả về `true`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu `X == nullptr && Y == nullptr`, trả về `true`.
- **Bước 2:** Kiểm tra nếu `X == nullptr || Y == nullptr || X->data != Y->data`, trả về `false`.
- **Bước 3:** Gọi đệ quy kiểm tra nhánh không hoán đổi: `noSwap = canConvertBySwaps(X->left, Y->left) && canConvertBySwaps(X->right, Y->right)`.
- **Bước 4:** Gọi đệ quy kiểm tra nhánh có hoán đổi: `withSwap = canConvertBySwaps(X->left, Y->right) && canConvertBySwaps(X->right, Y->left)`.
- **Bước 5:** Trả về `noSwap || withSwap`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Khi các nút trong cùng một mức có giá trị phân biệt: $O(\min(n, m))$ với $n, m$ là số nút của hai cây (do chỉ có tối đa 1 nhánh trong `noSwap` hoặc `withSwap` khớp ở mỗi nút).
  - Trường hợp xấu nhất khi mọi nút đều mang cùng một giá trị: $O(n^2)$ theo hệ thức truy hồi $T(n) \le 4 T(n/2) + O(1)$.
- **Độ phức tạp không gian:** $O(\min(h_1, h_2))$ cho ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai cây có thể chuyển đổi qua nhiều phép hoán đổi | Cây `X1` (9 nút) và `Y1` hoán đổi tại các nút `6, 3, 2` | `true` |
| 2 | Trường hợp biên: 2 cây rỗng, 1 rỗng 1 khác rỗng, 1 nút bằng nhau | `(null, null)`, `(null, 5)`, `(5, 5)` | `true`, `false`, `true` |
| 3 | Đặc biệt: cùng tập giá trị trùng/âm nhưng cấu trúc khác | `X3` (`3` và `4` ở 2 nhánh khác nhau) và `Y3` (`3` và `4` cùng làm con của một nút `2`) | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

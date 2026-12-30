# Bài 278: Determine if given binary tree is a subtree of another binary tree or not (Kiểm tra cây nhị phân có phải là cây con của cây khác hay không)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_278_determine_if_given_binary_tree_is_a_subtree_of_another_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai cây nhị phân `T` và `S`. Hãy kiểm tra xem cây `S` có phải là một **cây con (subtree)** của cây `T` hay không. Một cây `S` là cây con của `T` nếu tồn tại một nút trong `T` sao cho cây con bắt đầu từ nút đó (bao gồm toàn bộ con cháu của nó) giống hệt cả về cấu trúc lẫn giá trị với `S`. Cây rỗng luôn được xem là cây con của mọi cây.
- **Đầu vào (Input):** Hai con trỏ gốc `T` và `S`.
- **Đầu ra (Output):** `true` nếu `S` là cây con của `T`, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu duyệt mọi nút của `T` rồi kiểm tra trùng khớp với `S` thì trường hợp xấu nhất mất $O(N \cdot M)$.
Để đạt độ phức tạp tuyến tính **$O(N + M)$**, ta kết hợp **Tuần tự hóa Preorder có đánh dấu nút rỗng (Null markers)** và thuật toán tìm kiếm **KMP (Knuth-Morris-Pratt)**:
- Mỗi nút thật được biểu diễn bằng token `(true, val)` và mỗi nhánh `nullptr` được biểu diễn bằng token `(false, 0)`.
- Việc ghi nhận cả nút rỗng giúp dãy Preorder xác định duy nhất cấu trúc cây (không nhầm giữa con trái và con phải, cũng không bị nhập nhằng giữa các số nhiều chữ số như `12` với `1, 2`).
- Khi đó, `S` là cây con của `T` khi và chỉ khi dãy token của `S` là mảng con liên tiếp của dãy token của `T`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Xử lý trường hợp biên: nếu `S == nullptr` trả về `true`; nếu `T == nullptr` trả về `false`.
- **Bước 2:** Tuần tự hóa cây `T` thành `serializedT` và cây `S` thành `serializedS` theo thứ tự Preorder có đánh dấu `nullptr`.
- **Bước 3:** Xây dựng mảng `LPS` (Longest Prefix Suffix) cho `serializedS`.
- **Bước 4:** Dùng KMP kiểm tra `serializedS` có xuất hiện liên tiếp trong `serializedT` hay không và trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N + M)$, trong đó $N$ và $M$ lần lượt là số nút của cây `T` và `S` (tuần tự hóa mất $O(N + M)$ và KMP mất $O(N + M)$).
- **Độ phức tạp không gian:** $O(N + M)$ để lưu hai dãy token và mảng `LPS`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | `S` khớp hoàn toàn một nhánh của `T` | `T = [1..7]`, `S = [3, 6, 7]` | `true` |
| 2 | `S` thiếu nhánh con phải của nút `2` | `T = [1, 2, 3, 4, 5]`, `S = [2, 4]` | `false` |
| 3 | Lệch cấu trúc trái/phải, `S` rỗng, `T` rỗng | `[1, 2]` vs `[1, null, 2]`, `S = null`, `T = null` | `false`, `true`, `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 294: Check if given binary tree is height balanced or not (Kiểm tra cây nhị phân có cân bằng chiều cao hay không)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_294_check_if_given_binary_tree_is_height_balanced_or_not_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân. Hãy kiểm tra xem cây có **cân bằng chiều cao (height-balanced)** hay không. Một cây nhị phân được gọi là cân bằng chiều cao nếu với **mọi nút** trong cây, chênh lệch chiều cao giữa cây con trái và cây con phải không vượt quá `1` ($\lvert h_{\text{left}} - h_{\text{right}} \rvert \le 1$).
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Giá trị boolean `true` nếu cây cân bằng chiều cao, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Thay vì tính chiều cao lặp lại nhiều lần từ trên xuống (tốn $O(N^2)$), ta sử dụng cách tiếp cận **Bottom-up (từ dưới lên)** kết hợp tính chiều cao và kiểm tra điều kiện cân bằng trong cùng một lần duyệt DFS:
- Quy ước hàm `checkHeight(node)` trả về `-1` nếu cây con tại `node` bị mất cân bằng; ngược lại trả về chiều cao thực tế ($\ge 0$) của cây con đó.
- Ngay khi phát hiện một cây con trả về `-1`, lập tức cắt tỉa và trả về `-1` lên trên.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về chiều cao `0`.
2. **Bước 2:** Tính `leftHeight = checkHeight(root->left)`. Nếu `leftHeight == -1`, trả về `-1` ngay lập tức.
3. **Bước 3:** Tính `rightHeight = checkHeight(root->right)`. Nếu `rightHeight == -1`, trả về `-1` ngay lập tức.
4. **Bước 4:** Kiểm tra nếu `std::abs(leftHeight - rightHeight) > 1`, trả về `-1`.
5. **Bước 5:** Trả về `1 + std::max(leftHeight, rightHeight)`.
6. **Bước 6:** Hàm chính `isHeightBalanced(root)` trả về `checkHeight(root) != -1`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút chỉ được tính chiều cao đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây cho ngăn xếp đệ quy (tốt nhất $O(\log N)$, xấu nhất $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây cân bằng chiều cao | `[1, 2, 3, 4, 5, null, 6]` | `true` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[100]` | `true` và `true` |
| 3 | Cây bị lệch ngay từ nút gốc | `[1, 2, 3, 4, null, null, null, 5]` | `false` |
| 4 | Gốc có chiều cao 2 bên bằng nhau nhưng cây con mất cân bằng | Cây gốc có `lh = rh = 3`, nhánh `2` và `3` lệch | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

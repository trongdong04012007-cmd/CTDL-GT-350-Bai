# Bài 197: Check if given binary tree is complete binary tree or not (Kiểm tra cây nhị phân hoàn chỉnh)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_197_check_if_given_binary_tree_is_complete_binary_tree_or_n_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Hãy kiểm tra xem cây đó có phải là **cây nhị phân hoàn chỉnh (Complete Binary Tree)** hay không.
Một cây nhị phân được gọi là hoàn chỉnh khi mọi tầng (trừ tầng cuối cùng có thể chưa đầy) đều được điền đầy đủ nút, và tất cả các nút ở tầng cuối cùng phải được **dồn hết về phía bên trái**.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Giá trị `bool` (`true` nếu là cây nhị phân hoàn chỉnh, `false` nếu ngược lại).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **hàng đợi (`std::queue<Node*>`)** để duyệt cây theo thứ tự từng tầng (BFS), nhưng **đẩy cả con `nullptr` vào hàng đợi**.
- Trong một cây nhị phân hoàn chỉnh, khi duyệt BFS từ trên xuống, trái sang phải, một khi đã bắt gặp một con trỏ `nullptr` thì **không thể xuất hiện bất kỳ nút thực sự (khác `nullptr`) nào ở phía sau nó nữa**.
- Nếu phát hiện một nút khác `nullptr` sau khi đã đặt cờ `seenNull = true`, ta kết luận ngay cây không hoàn chỉnh.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `true` (cây rỗng được xem là hoàn chỉnh).
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`, đặt cờ `seenNull = false`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy nút `curr = q.front()`, xóa khỏi `q`.
   - Nếu `curr == nullptr`: đặt `seenNull = true`.
   - Ngược lại (`curr != nullptr`):
     - Nếu `seenNull == true`, trả về `false` ngay lập tức.
     - Đẩy `curr->left` và `curr->right` vào `q` (kể cả khi chúng là `nullptr`).
4. **Bước 4:** Nếu duyệt hết hàng đợi không vi phạm, trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Hàng đợi xử lý tối đa $2n + 1$ con trỏ (cả nút thật và con `nullptr`).
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân hoàn chỉnh 5 nút | `[1, 2, 3, 4, 5]` | `true` |
| 2a | Cây rỗng | `[]` | `true` |
| 2b | Cây 1 nút | `[10]` | `true` |
| 3 | Cây bị khuyết con phải của 2 nhưng 3 lại có con | `[1, 2, 3, 4, null, 6]` | `false` |
| 4 | Nút gốc thiếu con trái nhưng có con phải | `[1, null, 2]` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

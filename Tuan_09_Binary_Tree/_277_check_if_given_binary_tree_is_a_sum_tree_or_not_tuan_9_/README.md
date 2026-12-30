# Bài 277: Check if given binary tree is a sum tree or not (Kiểm tra cây nhị phân có phải là cây tổng hay không)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_277_check_if_given_binary_tree_is_a_sum_tree_or_not_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy kiểm tra xem cây đó có thỏa mãn tính chất **Sum Tree (cây tổng)** hay không. Một cây nhị phân là Sum Tree nếu với **mọi nút không phải nút lá**, giá trị của nút bằng tổng giá trị của tất cả các nút nằm trong cây con trái và cây con phải của nó (cây rỗng và nút lá mặc định được xem là Sum Tree).
- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** `true` nếu cây là Sum Tree, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu ở mỗi nút ta gọi riêng hàm tính tổng cho cây con trái và cây con phải thì độ phức tạp sẽ là $O(N^2)$ trong trường hợp cây lệch.
Để tối ưu xuống **$O(N)$**, ta dùng **duyệt hậu thứ tự (Post-order Traversal)** kết hợp truyền tham chiếu biến `subtreeSum`:
- Mỗi lời gọi đệ quy vừa trả về `bool` cho biết cây con hiện tại có hợp lệ hay không, vừa tính ra tổng `subtreeSum` của cây con đó để nút cha sử dụng ngay mà không cần duyệt lại.
- Dùng kiểu `long long` cho `subtreeSum` để tránh tràn số nguyên khi cộng nhiều giá trị `int`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `root == nullptr`, gán `subtreeSum = 0` và trả về `true`.
- **Bước 2:** Nếu `root` là nút lá (`root->left == nullptr && root->right == nullptr`), gán `subtreeSum = root->val` và trả về `true`.
- **Bước 3:** Gọi đệ quy kiểm tra cây con trái (lấy `leftSum`) và cây con phải (lấy `rightSum`). Nếu một trong hai nhánh trả về `false`, lập tức trả về `false`.
- **Bước 4:** Kiểm tra điều kiện `root->val == leftSum + rightSum`. Nếu sai, trả về `false`. Ngược lại, cập nhật `subtreeSum = root->val + leftSum + rightSum` và trả về `true`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, do mỗi nút chỉ được xử lý đúng 1 lần theo chiều từ dưới lên.
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy, với $H$ là chiều cao của cây.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây Sum Tree chuẩn | Cây `[44, 9, 13, 4, 5, 6, 7]` | `true` |
| 2 | Cây vi phạm tại nút trong (`3 != 4`) | Cây `[26, 10, 3, 4, 6, null, 4]` | `false` |
| 3 | Cây có số âm hợp lệ & biên (1 nút, rỗng) | `[-2, -2, 2, -1, -1]`, `[7]`, `[]` | `true`, `true`, `true` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

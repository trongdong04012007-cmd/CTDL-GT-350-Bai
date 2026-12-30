# Bài 276: In-place convert given binary tree to its sum tree (Chuyển đổi tại chỗ cây nhị phân thành cây tổng)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_276_in_place_convert_given_binary_tree_to_its_sum_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy biến đổi **tại chỗ (in-place)** cây đó sao cho giá trị mới của mỗi nút bằng tổng giá trị của tất cả các nút nằm trong cây con trái và cây con phải của nó trong cây ban đầu. Với các nút lá (không có cây con), giá trị mới sau khi chuyển đổi sẽ là `0`.
- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Cây nhị phân ban đầu được cập nhật giá trị tại chỗ thành Sum Tree (hàm trả về tổng các nút ban đầu của cây để phục vụ đệ quy).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **duyệt hậu thứ tự (Post-order Traversal)** bằng đệ quy:
- Để cập nhật được giá trị mới cho nút `root`, ta cần biết tổng ban đầu của cây con trái (`leftSum`) và cây con phải (`rightSum`).
- Khi xử lý xong hai cây con, ta lưu lại giá trị cũ `oldVal = root->val`, gán `root->val = leftSum + rightSum`, và trả về `oldVal + root->val` (chính là tổng toàn bộ các nút của cây con gốc `root` ban đầu) cho nút cha phía trên.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Nếu `root == nullptr`, trả về `0`.
- **Bước 2:** Gọi đệ quy `leftSum = convertToSumTree(root->left)` và `rightSum = convertToSumTree(root->right)`.
- **Bước 3:** Lưu `oldVal = root->val`, sau đó cập nhật `root->val = leftSum + rightSum`.
- **Bước 4:** Trả về `oldVal + root->val` cho lời gọi cha.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, do mỗi nút được thăm và cập nhật đúng 1 lần.
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy (không cấp phát thêm cấu trúc dữ liệu phụ ngoài cây), với $H$ là chiều cao cây.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (Preorder) | Output mong đợi (Preorder) |
| --- | --- | --- | --- |
| 1 | Cây nhị phân 8 nút cơ bản | `[1, 2, 4, 3, 5, 7, 8, 6]` | `[35, 4, 0, 26, 15, 0, 0, 0]` |
| 2 | Cây chứa các giá trị âm | `[10, -2, 8, -4, 6, 7, 5]` | `[20, 4, 0, 0, 12, 0, 0]` |
| 3 | Trường hợp biên: cây rỗng và cây 1 nút `[10]` | `[]` và `[10]` | `[]` và `[0]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

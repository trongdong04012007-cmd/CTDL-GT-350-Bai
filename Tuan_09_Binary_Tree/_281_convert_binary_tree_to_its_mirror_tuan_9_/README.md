# Bài 281: Convert binary tree to its mirror (Chuyển đổi cây nhị phân thành ảnh gương)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_281_convert_binary_tree_to_its_mirror_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy biến đổi cây đó (tại chỗ — in-place) thành **cây ảnh gương (mirror tree)** của chính nó, trong đó tại mọi nút của cây, hai cây con trái và phải bị hoán đổi vị trí cho nhau.

- **Input:** Con trỏ nút gốc `root` của cây nhị phân.
- **Output:** Cây nhị phân ban đầu sau khi đã được biến đổi thành ảnh gương.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để biến một cây thành ảnh gương của nó, ta chỉ cần đảm bảo:
1. Cây con trái trở thành ảnh gương của cây con trái cũ.
2. Cây con phải trở thành ảnh gương của cây con phải cũ.
3. Hoán đổi hai con trỏ `root->left` và `root->right`.

Ta sử dụng đệ quy duyệt cây theo thứ tự sau (Post-order DFS) để biến đổi các cây con trước, sau đó hoán đổi hai con trỏ con của nút hiện tại bằng `std::swap`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra điều kiện dừng: nếu `root == nullptr`, kết thúc hàm và quay lui.
- **Bước 2:** Gọi đệ quy `convertToMirror(root->left)` để đảo gương toàn bộ cây con trái.
- **Bước 3:** Gọi đệ quy `convertToMirror(root->right)` để đảo gương toàn bộ cây con phải.
- **Bước 4:** Hoán đổi hai con trỏ `root->left` và `root->right` bằng `std::swap(root->left, root->right)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút trong cây, vì mỗi nút được thăm và hoán đổi con trỏ đúng 1 lần.
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của cây cho ngăn xếp đệ quy (không cấp phát thêm bộ nhớ cho cây mới).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 7 nút | Preorder `[1, 2, 4, 5, 3, 6, 7]` | Cây ảnh gương có preorder `[1, 3, 7, 6, 2, 5, 4]` |
| 2 | Trường hợp biên: cây rỗng và cây 1 nút | Cây rỗng `nullptr`; Cây 1 nút `[-7]` | Cây rỗng `nullptr`; Cây 1 nút `[-7]` |
| 3 | Cây lệch có giá trị âm/trùng và đảo 2 lần | Cây `-5 -> left(10 -> right(-5))` | Đảo lần 1 thành `-5 -> right(10 -> left(-5))`; Đảo lần 2 khôi phục cây gốc |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

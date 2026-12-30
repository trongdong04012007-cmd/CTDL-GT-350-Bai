# Bài 289: In-place convert convert given Binary Tree to Doubly Linked List (Chuyển đổi tại chỗ cây nhị phân thành danh sách liên kết đôi)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_289_in_place_convert_convert_given_binary_tree_to_doubly_li_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân. Hãy chuyển đổi cây đó **tại chỗ (in-place)** thành một danh sách liên kết đôi (Doubly Linked List - DLL) theo thứ tự duyệt giữa (**Inorder**: trái $\rightarrow$ gốc $\rightarrow$ phải), trong đó con trỏ `left` đóng vai trò `prev` và con trỏ `right` đóng vai trò `next`.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Con trỏ nút đầu `head` của danh sách liên kết đôi tương ứng (không cấp phát thêm nút mới).

## 2. Ý tưởng & Cấu trúc dữ liệu
Thực hiện duyệt giữa (Inorder Traversal) và duy trì hai con trỏ tham chiếu:
- `head`: lưu nút đầu tiên được thăm trong phép duyệt giữa (nút ngoài cùng bên trái).
- `prev`: lưu nút vừa được xử lý ngay trước nút hiện tại.

Khi đến một nút `root`, ta liên kết hai chiều giữa `prev` và `root` (`prev->right = root` và `root->left = prev`), sau đó cập nhật `prev = root`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `head = nullptr` và `prev = nullptr`.
2. **Bước 2:** Trong hàm đệ quy `convertHelper(root, head, prev)`, nếu `root == nullptr` thì dừng.
3. **Bước 3:** Gọi đệ quy xử lý cây con bên trái: `convertHelper(root->left, head, prev)`.
4. **Bước 4:** Nếu `prev == nullptr`, gán `head = root`; ngược lại gán `prev->right = root` và `root->left = prev`. Sau đó cập nhật `prev = root`.
5. **Bước 5:** Gọi đệ quy xử lý cây con bên phải: `convertHelper(root->right, head, prev)`.
6. **Bước 6:** Đảm bảo `head->left = nullptr` (nếu `head != nullptr`) và trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút được thăm và nối con trỏ đúng một lần.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây cho ngăn xếp đệ quy (trung bình $O(\log N)$ nếu cây cân bằng, xấu nhất $O(N)$ nếu cây lệch); không dùng thêm bộ nhớ cho các nút.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 7 nút | `[1, 2, 3, 4, 5, 6, 7]` | `4 <-> 2 <-> 5 <-> 1 <-> 6 <-> 3 <-> 7` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[99]` | `[]` và `[99]` |
| 3 | Cây lệch trái chứa giá trị âm | `-1 -> L:-2 -> L:-3 -> R:-4` | `-3 <-> -4 <-> -2 <-> -1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 274: Determine if given two nodes are cousins of each other (Kiểm tra hai nút có phải là anh em họ trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_274_determine_if_given_two_nodes_are_cousins_of_each_other_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có các giá trị nút phân biệt và hai giá trị `a`, `b`. Hãy xác định xem hai nút mang giá trị `a` và `b` có phải là **anh em họ (cousins)** của nhau hay không.
Hai nút được gọi là anh em họ nếu:
1. Chúng nằm ở **cùng một độ sâu (cùng tầng)**.
2. Chúng có **nút cha khác nhau** (không phải anh em ruột).
- **Đầu vào (Input):** Con trỏ gốc `root` và hai số nguyên `a`, `b`.
- **Đầu ra (Output):** `true` nếu hai nút là anh em họ, ngược lại `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Để kiểm tra điều kiện anh em họ, ta chỉ cần biết **độ sâu (`level`)** và **con trỏ cha (`parent`)** của cả hai nút `a` và `b`.
- Sử dụng cấu trúc `NodeInfo` lưu `parent`, `level`, `found` cho mỗi nút cần tìm.
- Thực hiện **một lần duyệt DFS** từ gốc `root` để tìm thông tin của cả `a` và `b`, dừng sớm ngay khi cả hai nút đã được tìm thấy.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra điều kiện biên: nếu `root == nullptr` hoặc `a == b` thì trả về `false`.
- **Bước 2:** Khởi tạo hai biến `infoA`, `infoB` kiểu `NodeInfo` và gọi hàm DFS `findNodesInfo(root, nullptr, 0, a, b, infoA, infoB)`.
- **Bước 3:** Trong hàm DFS, tại mỗi nút `curr`:
  - Nếu `curr->val == a` hoặc `curr->val == b`, ghi nhận `parent`, `level` và đánh dấu `found = true`.
  - Nếu cả hai đều đã `found`, kết thúc nhánh tìm kiếm sớm.
  - Đệ quy tiếp sang `curr->left` và `curr->right` với `parent = curr` và `level + 1`.
- **Bước 4:** Sau khi duyệt xong, kiểm tra nếu cả hai nút đều tồn tại, `infoA.level == infoB.level` và `infoA.parent != infoB.parent` thì trả về `true`, ngược lại `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, do chỉ duyệt qua mỗi nút tối đa 1 lần.
- **Độ phức tạp không gian:** $O(H)$ cho ngăn xếp đệ quy, trong đó $H$ là chiều cao của cây ($O(\log N)$ với cây cân bằng và $O(N)$ với cây lệch).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai nút cùng tầng, khác cha | Cây `[1..7]`, `a = 4, b = 6` | `true` |
| 2 | Hai nút cùng tầng, cùng cha (anh em ruột) | Cây `[1..7]`, `a = 4, b = 5` | `false` |
| 3 | Hai nút khác tầng | Cây `[1..7]`, `a = 2, b = 6` | `false` |
| 4 | Nút không tồn tại hoặc cây rỗng | `(4, 99)` và cây rỗng `(1, 2)` | `false` và `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

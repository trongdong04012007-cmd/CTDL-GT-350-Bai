# Bài 198: Print Diagonal Traversal of Binary Tree (Duyệt đường chéo của cây nhị phân)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_198_print_diagonal_traversal_of_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Hãy in các nút của cây theo **từng đường chéo có độ dốc hướng xuống bên phải** (từ trên xuống dưới, từ phải sang trái theo góc nghiêng 45 độ):
- Tất cả các nút nằm trên đường đi theo con phải (`right`) đều thuộc cùng một đường chéo.
- Khi rẽ sang con trái (`left`), ta chuyển sang đường chéo kế tiếp bên dưới.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng hai chiều `std::vector<std::vector<int>>`, mỗi mảng con tương ứng với một đường chéo theo thứ tự từ trên xuống.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **hàng đợi (`std::queue<Node*>`)** để xử lý từng đường chéo một cách tuần tự mà không cần dùng bảng băm (`map`) hay đệ quy:
- Các nút hiện có trong hàng đợi ở đầu mỗi vòng lặp tạo thành các điểm xuất phát của đường chéo hiện tại.
- Với mỗi điểm xuất phát `curr` lấy từ hàng đợi, ta đi dọc theo toàn bộ nhánh `curr = curr->right` và ghi vào đường chéo hiện tại.
- Trên đường đi đó, bất cứ nút nào có con trái (`curr->left != nullptr`) thì con trái đó thuộc đường chéo tiếp theo, nên ta đẩy ngay vào hàng đợi `q`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về danh sách rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy số lượng nút đầu mối thuộc đường chéo hiện tại: `sz = q.size()`.
   - Tạo mảng `diag` cho đường chéo hiện tại.
   - Lặp `sz` lần:
     - Pop nút `curr` khỏi `q`.
     - Trong khi `curr != nullptr`:
       - Thêm `curr->val` vào `diag`.
       - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `q`.
       - Di chuyển sang phải: `curr = curr->right`.
   - Thêm `diag` vào mảng kết quả `result`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Mỗi nút được duyệt và đẩy vào hàng đợi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi (chứa các nút đầu mối của đường chéo kế tiếp) và mảng kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân có 3 đường chéo | `[1, 2, 3, 4, null, 5, 6, null, null, 7, 8]` | `[[1, 3, 6], [2, 5, 8], [4, 7]]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây 1 nút | `[5]` | `[[5]]` |
| 3 | Cây lệch trái toàn phần với giá trị âm | `[-1, -2, null, -3]` | `[[-1], [-2], [-3]]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

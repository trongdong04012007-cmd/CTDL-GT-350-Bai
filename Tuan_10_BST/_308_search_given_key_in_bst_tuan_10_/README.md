# Bài 308: Search given key in BST (Tìm kiếm khóa cho trước trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_308_search_given_key_in_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một khóa số nguyên `key`. Hãy tìm xem `key` có xuất hiện trong cây hay không và trả về con trỏ tới nút chứa khóa đó (hoặc `nullptr` nếu không tìm thấy).

- **Đầu vào:** Con trỏ gốc `const Node* root` và khóa `key`.
- **Đầu ra:** Con trỏ tới nút chứa `key` nếu tồn tại, ngược lại là `nullptr`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nhờ tính chất sắp xếp của BST, tại mỗi nút đang xét, ta có thể loại bỏ hoàn toàn một nửa không gian tìm kiếm:
- Nếu `key == curr->data`: tìm thấy nút cần tìm.
- Nếu `key < curr->data`: khóa chỉ có thể nằm ở cây con trái.
- Nếu `key > curr->data`: khóa chỉ có thể nằm ở cây con phải.

Cài đặt bằng vòng lặp `while` giúp đạt độ phức tạp không gian phụ $O(1)$ thay vì dùng ngăn xếp đệ quy.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo con trỏ duyệt `curr = root`.
2. **Bước 2:** Lặp khi `curr != nullptr`:
   - Nếu `key == curr->data`, trả về `curr`.
   - Nếu `key < curr->data`, cập nhật `curr = curr->left`.
   - Ngược lại, cập nhật `curr = curr->right`.
3. **Bước 3:** Khi vòng lặp kết thúc mà chưa tìm thấy, trả về `nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(H)$ với $H$ là chiều cao cây ($O(\log N)$ trung bình trên BST cân bằng, $O(N)$ nếu cây lệch).
- **Độ phức tạp không gian:** $O(1)$ vì sử dụng tìm kiếm lặp, không tốn bộ nhớ ngăn xếp đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input (BST `[15,10,20,8,12,16,25,-5]`, khóa tìm) | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tìm thấy nút gốc | `key = 15` | `Found` |
| 2 | Tìm thấy nút lá âm | `key = -5` | `Found` |
| 3 | Tìm thấy nút trung gian | `key = 12` | `Found` |
| 4 | Khóa nằm giữa nhưng không tồn tại | `key = 18` | `Not found` |
| 5 | Khóa lớn hơn mọi nút | `key = 100` | `Not found` |
| 6 | Tìm trên cây rỗng | Cây `nullptr`, `key = 10` | `Not found` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

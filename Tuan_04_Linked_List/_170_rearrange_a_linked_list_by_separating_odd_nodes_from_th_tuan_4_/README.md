# Bài 170: Rearrange a Linked List by Separating Odd Nodes from the Even Ones (Sắp xếp lại danh sách liên kết bằng cách tách các node lẻ và chẵn)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_170_rearrange_a_linked_list_by_separating_odd_nodes_from_th_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn chứa các số nguyên. Hãy sắp xếp lại danh sách sao cho tất cả các node có giá trị **chẵn** đứng trước tất cả các node có giá trị **lẻ**, đồng thời giữ nguyên thứ tự xuất hiện tương đối giữa các phần tử cùng tính chẵn/lẻ.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ `head` của danh sách mới có nhóm số chẵn đứng đầu và nhóm số lẻ nối tiếp phía sau.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng kỹ thuật **hai danh sách giả (two dummy nodes)** gồm `evenDummy` để gom các node mang giá trị chẵn và `oddDummy` để gom các node mang giá trị lẻ.
- Bằng cách nối trực tiếp các node hiện có thông qua thay đổi con trỏ `next` mà không cấp phát thêm node động mới, thuật toán bảo toàn thứ tự tương đối và đạt bộ nhớ phụ $O(1)$.
- Lưu ý kiểm tra số chẵn bằng `curr->data % 2 == 0` để xử lý chính xác cho cả số âm (vì trong C++, số lẻ âm có phép chia dư `-1` chứ không phải `1`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Tạo hai node giả `evenDummy` và `oddDummy` trên stack cùng hai con trỏ đuôi `evenTail = &evenDummy` và `oddTail = &oddDummy`.
2. **Bước 2:** Duyệt từng node `curr` từ `head` đến hết danh sách:
   - Lưu lại `nextNode = curr->next` và ngắt `curr->next = nullptr`.
   - Nếu `curr->data % 2 == 0`: nối `evenTail->next = curr` và cập nhật `evenTail = curr`.
   - Ngược lại: nối `oddTail->next = curr` và cập nhật `oddTail = curr`.
   - Chuyển sang `curr = nextNode`.
3. **Bước 3:** Nối đuôi danh sách chẵn với đầu danh sách lẻ: `evenTail->next = oddDummy.next`.
4. **Bước 4:** Trả về `evenDummy.next` (nếu không có phần tử chẵn nào, giá trị này chính là đầu danh sách lẻ hoặc `nullptr` nếu danh sách rỗng).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số phần tử của danh sách, do mỗi node chỉ được xét đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ tạo hai node giả cố định trên stack và thao tác nối lại con trỏ tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách chẵn lẻ xen kẽ | `[1, 2, 3, 4, 5, 6, 7, 8, 9, 10]` | `[2, 4, 6, 8, 10, 1, 3, 5, 7, 9]` |
| 2 | Toàn bộ là số chẵn | `[2, 4, 6, 8]` | `[2, 4, 6, 8]` |
| 3 | Toàn bộ là số lẻ | `[1, 3, 5, 7]` | `[1, 3, 5, 7]` |
| 4 | Danh sách rỗng | `[]` | `[]` |
| 5 | Danh sách chỉ có 1 phần tử | `[11]` | `[11]` |
| 6 | Chứa số âm và số `0` | `[-3, -2, 0, 5, -4, 7, -1]` | `[-2, 0, -4, -3, 5, 7, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

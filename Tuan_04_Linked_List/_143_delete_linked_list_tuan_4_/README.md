# Bài 143: Delete Linked List (Xóa toàn bộ danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_143_delete_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn được cấp phát động với con trỏ đầu `head`. Hãy giải phóng toàn bộ bộ nhớ của tất cả các nút trong danh sách một cách an toàn và đặt lại `head = nullptr` để tránh lỗi con trỏ treo (dangling pointer) hoặc rò rỉ bộ nhớ (memory leak).

- **Đầu vào (Input):** Tham chiếu tới con trỏ đầu `Node*& head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Toàn bộ các nút được giải phóng khỏi heap, `head` trở thành `nullptr` và trả về số nút đã xóa.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Tại sao không thể chỉ gán `head = nullptr`?** Trong C/C++, nếu chỉ đặt `head = nullptr` mà không `delete` từng nút, vùng nhớ của các nút vẫn bị chiếm dụng trên heap gây rò rỉ bộ nhớ.
- **Lưu con trỏ kế tiếp trước khi xóa:** Nếu gọi `delete current` trước khi đọc `current->next`, ta sẽ truy cập vùng nhớ đã giải phóng (undefined behavior). Vì vậy cần lưu `nextNode = current->next` trước rồi mới giải phóng `current`.
- **Truyền tham chiếu `Node*& head`:** Sau khi xóa xong toàn bộ danh sách, gán `head = nullptr` để bên gọi nhận biết danh sách đã rỗng và không sử dụng lại vùng nhớ cũ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Đặt `current = head` và `deletedCount = 0`.
2. **Bước 2 (Lặp giải phóng từng nút):** Trong khi `current != nullptr`:
   - Lưu con trỏ nút kế tiếp: `Node* nextNode = current->next`.
   - Giải phóng nút hiện tại: `delete current`.
   - Cập nhật `current = nextNode` và tăng `deletedCount`.
3. **Bước 3 (Đặt lại con trỏ đầu):** Gán `head = nullptr` và trả về `deletedCount`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút trong danh sách (phải đi qua và giải phóng từng nút một).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (chỉ dùng hai con trỏ tạm `current` và `nextNode`).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách nhiều phần tử | `[10, 20, 30, 40]` | `deleted=4`, `headIsNull=1` |
| 2 | Danh sách chỉ có 1 phần tử | `[5]` | `deleted=1`, `headIsNull=1` |
| 3 | Danh sách rỗng ban đầu | `nullptr` | `deleted=0`, `headIsNull=1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

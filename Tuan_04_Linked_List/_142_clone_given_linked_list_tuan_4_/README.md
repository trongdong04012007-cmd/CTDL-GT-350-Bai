# Bài 142: Clone given Linked List (Sao chép một danh sách liên kết cho trước)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_142_clone_given_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn với con trỏ đầu `head`. Hãy tạo một bản sao hoàn chỉnh (**deep clone**) của danh sách đó sao cho các nút trong danh sách mới có cùng thứ tự giá trị nhưng nằm ở các vùng nhớ hoàn toàn độc lập với danh sách gốc.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn ban đầu.
- **Đầu ra (Output):** Con trỏ đầu của danh sách liên kết mới được sao chép độc lập.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Sao chép sâu vs. Sao chép nông:** Nếu chỉ gán `cloned = head`, cả hai con trỏ cùng trỏ về một chuỗi nút; thay đổi hoặc giải phóng danh sách gốc sẽ làm hỏng danh sách sao chép. Do đó cần cấp phát nút mới cho từng phần tử.
- **Kỹ thuật nút giả (`dummy node`):** Khởi tạo `Node dummy(0)` trên stack và con trỏ `tail = &dummy`. Với mỗi nút ở danh sách gốc, ta cấp phát nút mới và gắn trực tiếp vào `tail->next`, loại bỏ hoàn toàn các nhánh `if/else` xử lý riêng nút đầu tiên cũng như tránh chi phí ngăn xếp đệ quy $O(n)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo nút giả):** Tạo `Node dummy(0)` và đặt `tail = &dummy`, `curr = head`.
2. **Bước 2 (Duyệt danh sách gốc):** Lặp khi `curr != nullptr`:
   - Cấp phát nút mới `new Node(curr->data)` và gán vào `tail->next`.
   - Tiến `tail = tail->next` và `curr = curr->next`.
3. **Bước 3 (Trả về kết quả):** Trả về `dummy.next` (nếu danh sách gốc rỗng, vòng lặp không chạy và `dummy.next` tự động bằng `nullptr`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút trong danh sách gốc, do duyệt qua mỗi nút đúng một lần.
- **Độ phức tạp không gian:** $O(n)$ cho $n$ nút mới của danh sách kết quả; không gian phụ trợ cho thuật toán lặp chỉ là $O(1)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách nhiều phần tử và kiểm tra độc lập | `[1, 2, 3, 4, 5]`, sửa `orig[0] = 999` | Bản sao vẫn là `[1, 2, 3, 4, 5]` |
| 2 | Danh sách rỗng | `nullptr` | `nullptr` |
| 3 | Giải phóng bản gốc khi có số âm/trùng | `[-5, -5, 0, 10]`, xóa bản gốc trước | Bản sao vẫn giữ `[-5, -5, 0, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

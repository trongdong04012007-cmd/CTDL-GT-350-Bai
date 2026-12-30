# Bài 161: Delete every N nodes in a linked list after skipping M nodes (Xóa N node sau mỗi M node trong danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_161_delete_every_n_nodes_in_a_linked_list_after_skipping_m_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn và hai số nguyên không âm `M` và `N`. Hãy duyệt danh sách từ đầu đến cuối theo quy luật: giữ lại `M` node, sau đó xóa `N` node kế tiếp, rồi lặp lại quá trình này cho đến khi hết danh sách.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn và hai số nguyên `M`, `N`.
- **Đầu ra:** Con trỏ đầu `head` sau khi đã xóa các node theo quy luật và giải phóng bộ nhớ của các node bị xóa.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng:**
  - Dùng một con trỏ `curr` để di chuyển qua các đoạn cần giữ và xóa.
  - Ở mỗi chu kỳ, cho `curr` đi qua `M - 1` bước để đứng đúng tại node thứ `M` (node cuối cùng của đoạn được giữ lại).
  - Sau đó dùng một con trỏ phụ `del` bắt đầu từ `curr->next` để đi và giải phóng tối đa `N` node tiếp theo.
  - Cuối cùng nối `curr->next = del` và gán `curr = del` để bắt đầu chu kỳ tiếp theo.
  - Xử lý riêng các trường hợp biên: danh sách rỗng, `N <= 0` (không xóa gì), `M <= 0` (xóa toàn bộ danh sách).

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `head == nullptr` hoặc `n <= 0`, trả về `head`. Nếu `m <= 0`, giải phóng toàn bộ danh sách và trả về `nullptr`.
2. **Bước 2:** Khởi tạo `curr = head`.
3. **Bước 3:** Lặp khi `curr != nullptr`:
   - Cho `curr` tiến `m - 1` bước (nếu chưa chạm `nullptr`) để tới node cuối cùng của đoạn cần giữ.
   - Nếu `curr == nullptr`, thoát vòng lặp.
   - Khởi tạo `del = curr->next`. Lặp tối đa `n` lần khi `del != nullptr`: lưu `temp = del`, tiến `del = del->next`, và gọi `delete temp`.
   - Nối lại liên kết bằng `curr->next = del` và cập nhật `curr = del`.
4. **Bước 4:** Trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(L)$ với $L$ là số node của danh sách, do mỗi node được duyệt qua hoặc xóa đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ do chỉ sử dụng một vài con trỏ tạm tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `list = [1..10]`, `M = 2`, `N = 2` | `[1, 2, 5, 6, 9, 10]` |
| 2 | Số node còn lại ít hơn `N` | `list = [1, 2, 3, 4, 5]`, `M = 3`, `N = 4` | `[1, 2, 3]` |
| 3 | Biên `M = 0` (xóa toàn bộ) | `list = [10, 20, 30]`, `M = 0`, `N = 2` | `[]` |
| 4 | Biên `N = 0` (giữ nguyên) | `list = [5, 6, 7]`, `M = 2`, `N = 0` | `[5, 6, 7]` |
| 5 | Danh sách rỗng | `list = []`, `M = 2`, `N = 3` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

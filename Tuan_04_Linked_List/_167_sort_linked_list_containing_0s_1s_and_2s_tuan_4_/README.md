# Bài 167: Sort linked list containing 0’s, 1’s and 2’s (Sắp xếp danh sách liên kết chứa các giá trị 0, 1 và 2)

- **Tuần:** Tuần 4 — Linked List, Sorting
- **Thư mục:** `_167_sort_linked_list_containing_0s_1s_and_2s_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn mà giá trị của mỗi node chỉ nhận một trong ba số `0`, `1`, hoặc `2`. Hãy sắp xếp danh sách này theo thứ tự tăng dần (`0` đứng đầu, đến `1`, cuối cùng là `2`) trong thời gian tuyến tính $O(n)$ và không gian phụ $O(1)$, ưu tiên thay đổi liên kết con trỏ thay vì ghi đè dữ liệu trong node.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn chỉ chứa các giá trị `0`, `1`, `2`.
- **Đầu ra:** Con trỏ đầu `head` của danh sách đã được sắp xếp tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`) kết hợp 3 node giả (dummy nodes).
- **Ý tưởng:**
  - Thay vì đếm tần suất rồi ghi đè lại `data` (có thể gây vấn đề nếu node chứa thêm dữ liệu vệ tinh đi kèm), ta tạo 3 danh sách con riêng biệt cho các node `0`, `1` và `2` thông qua 3 node giả `zeroDummy`, `oneDummy`, `twoDummy`.
  - Duyệt qua từng node của danh sách gốc, tách node đó ra và gắn vào đuôi của danh sách tương ứng (`zeroTail`, `oneTail`, hoặc `twoTail`).
  - Cuối cùng nối đuôi danh sách `0` với đầu danh sách `1` (hoặc đầu danh sách `2` nếu danh sách `1` rỗng), và nối đuôi danh sách `1` với đầu danh sách `2`. Cách làm này vừa đảm bảo tính ổn định (stable) vừa chỉ cần đúng **1 lượt duyệt**.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `head == nullptr || head->next == nullptr`, trả về `head`.
2. **Bước 2:** Khởi tạo 3 node giả `zeroDummy`, `oneDummy`, `twoDummy` và 3 con trỏ đuôi tương ứng `zeroTail`, `oneTail`, `twoTail`.
3. **Bước 3:** Duyệt `curr = head` đến `nullptr`:
   - Lưu `nxt = curr->next` và ngắt `curr->next = nullptr`.
   - Nếu `curr->data == 0`, nối `curr` vào `zeroTail`; nếu `1`, nối vào `oneTail`; ngược lại nối vào `twoTail`.
   - Tiến `curr = nxt`.
4. **Bước 4:** Nối 3 danh sách:
   - `zeroTail->next = (oneDummy.next != nullptr) ? oneDummy.next : twoDummy.next;`
   - `oneTail->next = twoDummy.next;`
5. **Bước 5:** Trả về `zeroDummy.next`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của danh sách, chỉ duyệt danh sách gốc đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ vì chỉ dùng 3 node giả cố định trên stack và vài con trỏ tạm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Đầy đủ 0, 1, 2 xen kẽ | `[0, 1, 2, 2, 1, 0, 0, 2, 0, 1, 1, 0]` | `[0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2]` |
| 2 | Thiếu nhóm 1 ở giữa | `[2, 0, 2, 0, 2]` | `[0, 0, 2, 2, 2]` |
| 3 | Thứ tự đảo ngược hoàn toàn | `[2, 2, 1, 1, 0, 0]` | `[0, 0, 1, 1, 2, 2]` |
| 4 | Danh sách rỗng | `[]` | `[]` |
| 5 | Một phần tử | `[1]` | `[1]` |
| 6 | Toàn cùng một giá trị | `[2, 2, 2]` | `[2, 2, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

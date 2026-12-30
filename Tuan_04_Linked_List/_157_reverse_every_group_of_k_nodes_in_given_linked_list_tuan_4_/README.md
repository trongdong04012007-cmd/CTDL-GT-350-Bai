# Bài 157: Reverse every group of k nodes in given linked list (Đảo ngược từng nhóm k nút trong danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_157_reverse_every_group_of_k_nodes_in_given_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn và số nguyên dương $k$. Hãy đảo ngược từng nhóm gồm $k$ nút liên tiếp trong danh sách. Nếu nhóm cuối cùng có ít hơn $k$ nút, nhóm đó cũng được đảo ngược tương tự.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn và số nguyên `k`.
- **Đầu ra (Output):** Con trỏ đầu của danh sách sau khi đã đảo ngược từng nhóm $k$ nút.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`) cùng nút giả `dummy` để quản lý đầu danh sách đồng nhất qua các nhóm.
- **Ý tưởng:** Chia danh sách thành từng khối độ dài tối đa $k$ và đảo ngược tại chỗ bằng phương pháp lặp ($O(1)$ không gian phụ, tránh tràn ngăn xếp nếu danh sách rất dài). Sau khi đảo xong một nhóm bắt đầu từ `groupStart` và kết thúc ở `prev`, nút đầu cũ `groupStart` trở thành nút cuối của nhóm đó; ta nối `prevGroupTail->next = prev` và gắn `groupStart->next = curr` để nối sang nhóm kế tiếp.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `head == nullptr` hoặc `k <= 1`, trả về `head`.
2. **Bước 2:** Khởi tạo nút giả `dummy(0)` với `dummy.next = head`, đặt `prevGroupTail = &dummy` và `curr = head`.
3. **Bước 3:** Lặp trong khi `curr != nullptr`:
   - Lưu `groupStart = curr`, khởi tạo `prev = nullptr` và `count = 0`.
   - Đảo ngược tối đa `k` nút (khi `curr != nullptr && count < k`) bằng kỹ thuật 3 con trỏ tiêu chuẩn, tăng `count`.
   - Cập nhật liên kết nhóm: `prevGroupTail->next = prev`, `groupStart->next = curr`, rồi dịch `prevGroupTail = groupStart`.
4. **Bước 4:** Trả về `dummy.next`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là tổng số nút, vì mỗi nút được xử lý đúng một lần trong quá trình duyệt và đảo ngược.
- **Độ phức tạp không gian:** $O(1)$ do thực hiện hoàn toàn bằng vòng lặp tại chỗ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Độ dài không chia hết cho k | `List = [1, 2, 3, 4, 5, 6, 7, 8], k = 3` | `[3, 2, 1, 6, 5, 4, 8, 7]` |
| 2 | Độ dài chia hết cho k | `List = [1, 2, 3, 4, 5, 6], k = 2` | `[2, 1, 4, 3, 6, 5]` |
| 3 | Giá trị biên k = 1 | `List = [10, 20, 30], k = 1` | `[10, 20, 30]` |
| 4 | k lớn hơn độ dài, có số âm & trùng lặp | `List = [-1, 0, -1, 5], k = 10` | `[5, -1, 0, -1]` |
| 5 | Danh sách rỗng | `List = [], k = 3` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

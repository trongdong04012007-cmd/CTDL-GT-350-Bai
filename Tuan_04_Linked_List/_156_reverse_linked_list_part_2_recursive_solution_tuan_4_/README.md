# Bài 156: Reverse linked list | Part 2 (Recursive Solution) (Đảo ngược danh sách liên kết — Phần 2: Giải pháp đệ quy)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_156_reverse_linked_list_part_2_recursive_solution_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn với con trỏ đầu `head`. Hãy đảo ngược thứ tự các nút trong danh sách bằng giải thuật đệ quy và trả về con trỏ đầu mới.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ đầu mới của danh sách sau khi đảo ngược.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`) và ngăn xếp lời gọi đệ quy (call stack).
- **Ý tưởng:** Chia danh sách thành nút đầu `head` và phần danh sách con `head->next`. Giả sử lời gọi đệ quy `reverseRecursive(head->next)` đã đảo ngược xong phần đuôi và trả về `newHead` (chính là nút cuối cũ). Khi quay lui, nút `head->next` hiện là nút cuối của danh sách con đã đảo ngược, ta chỉ cần gắn `head->next->next = head` và đặt `head->next = nullptr`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Điều kiện dừng):** Nếu `head == nullptr` hoặc `head->next == nullptr`, trả về trực tiếp `head`.
2. **Bước 2 (Gọi đệ quy):** Gọi `Node* newHead = reverseRecursive(head->next)` để đảo ngược phần còn lại.
3. **Bước 3 (Nối ngược khi quay lui):** Đặt `head->next->next = head` để nút phía sau trỏ ngược lại `head`, đồng thời gán `head->next = nullptr` để tránh tạo chu trình.
4. **Bước 4:** Trả về `newHead` xuyên suốt quá trình quay lui.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số lượng nút trong danh sách, vì hàm đệ quy đi qua mỗi nút một lần.
- **Độ phức tạp không gian:** $O(n)$ cho bộ nhớ ngăn xếp gọi hàm (call stack) với độ sâu đệ quy bằng $n$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách nhiều phần tử | `[1, 2, 3, 4, 5]` | `[5, 4, 3, 2, 1]` |
| 2 | Danh sách 1 phần tử | `[99]` | `[99]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách có số âm và trùng lặp | `[-10, 20, 20, -30]` | `[-30, 20, 20, -10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

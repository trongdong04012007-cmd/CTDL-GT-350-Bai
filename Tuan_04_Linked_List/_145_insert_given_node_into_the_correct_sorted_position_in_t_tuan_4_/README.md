# Bài 145: Insert given node into the correct sorted position in the given sorted linked list (Chèn node vào đúng vị trí đã sắp xếp trong danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_145_insert_given_node_into_the_correct_sorted_position_in_t_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn đã được sắp xếp theo thứ tự tăng dần và một node mới `newNode`. Hãy chèn `newNode` vào đúng vị trí sao cho danh sách vẫn giữ nguyên thứ tự tăng dần.
- **Input:** Con trỏ đầu `head` của danh sách liên kết đơn đã sắp xếp và con trỏ `newNode`.
- **Output:** Danh sách liên kết đơn sau khi chèn `newNode` vào đúng vị trí.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng **node giả (dummy node)** đặt trước `head` (`dummy.next = head`).
- Nhờ có `dummy`, trường hợp chèn vào đầu danh sách hoặc danh sách ban đầu rỗng được xử lý đồng nhất với trường hợp chèn vào giữa hoặc cuối danh sách mà không cần nhánh `if` riêng cho `head`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `newNode == nullptr` thì kết thúc hàm ngay.
2. **Bước 2:** Tạo `Node dummy(0)` với `dummy.next = head`, khởi tạo con trỏ duyệt `curr = &dummy`.
3. **Bước 3:** Duyệt vòng lặp `while (curr->next != nullptr && curr->next->data < newNode->data)` để dịch `curr` tới node đứng ngay trước vị trí cần chèn.
4. **Bước 4:** Nối `newNode` vào sau `curr`: gán `newNode->next = curr->next` và `curr->next = newNode`.
5. **Bước 5:** Cập nhật lại `head = dummy.next`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ trong trường hợp xấu nhất (chèn vào cuối danh sách có $N$ phần tử), và $O(1)$ nếu chèn ở đầu danh sách.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng biến con trỏ và một node giả trên stack.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn vào giữa danh sách | `list=[1 -> 3 -> 5 -> 7], newNode=4` | `[1 -> 3 -> 4 -> 5 -> 7]` |
| 2 | Chèn vào danh sách rỗng | `list=[], newNode=10` | `[10]` |
| 3 | Chèn đầu, cuối và giá trị âm/trùng lặp | `list=[-5 -> 0 -> 5 -> 5]`, chèn `-10, 5, 20` | `[-10 -> -5 -> 0 -> 5 -> 5 -> 5 -> 20]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

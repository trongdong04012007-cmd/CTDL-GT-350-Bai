# Bài 164: Move last node to front in a given Linked List (Chuyển node cuối cùng lên đầu danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_164_move_last_node_to_front_in_a_given_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn. Hãy di chuyển node cuối cùng của danh sách lên làm node đầu tiên (head), giữ nguyên thứ tự tương đối của các node còn lại.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Đầu ra:** Con trỏ đầu `head` mới sau khi đưa node cuối lên đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng:**
  - Nếu danh sách rỗng hoặc chỉ có 1 node thì không cần thay đổi gì.
  - Ngược lại, dùng hai con trỏ `prev` và `last` duyệt đến khi `last->next == nullptr`. Khi đó `last` là node cuối cùng và `prev` là node đứng ngay trước nó.
  - Ngắt đuôi tại `prev` (`prev->next = nullptr`), trỏ `last->next = head`, rồi cập nhật `head = last`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `head == nullptr || head->next == nullptr` thì trả về `head`.
2. **Bước 2:** Khởi tạo `prev = nullptr`, `last = head`.
3. **Bước 3:** Lặp khi `last->next != nullptr`: cập nhật `prev = last` và `last = last->next`.
4. **Bước 4:** Cập nhật liên kết: `prev->next = nullptr`, `last->next = head`, `head = last`.
5. **Bước 5:** Trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số node trong danh sách vì cần duyệt một lần để tìm node cuối và node kế cuối.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng 2 con trỏ tạm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách nhiều phần tử | `[1, 2, 3, 4, 5]` | `[5, 1, 2, 3, 4]` |
| 2 | Danh sách 2 phần tử | `[10, 20]` | `[20, 10]` |
| 3 | Danh sách 1 phần tử | `[99]` | `[99]` |
| 4 | Danh sách rỗng | `[]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

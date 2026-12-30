# Bài 138: Introduction to Linked Lists (Giới thiệu về Danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_138_introduction_to_linked_lists_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Danh sách liên kết đơn (Singly Linked List)** cơ bản nhằm minh họa cách biểu diễn các nút rời rạc trong bộ nhớ, liên kết chúng thành chuỗi thông qua con trỏ `next`, đồng thời thực hiện các thao tác nền tảng gồm: khởi tạo nút, nối nút, duyệt danh sách, đếm số lượng phần tử, tìm kiếm giá trị và giải phóng bộ nhớ.

- **Đầu vào (Input):** Các giá trị số nguyên được tạo thành các nút liên kết với nhau (bao gồm danh sách nhiều nút, 1 nút và danh sách rỗng).
- **Đầu ra (Output):** Mảng giá trị thu được khi duyệt, độ dài danh sách và kết quả tìm kiếm giá trị mục tiêu.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Đặc điểm của Linked List:** Khác với mảng tĩnh/động lưu các phần tử liên tiếp trên RAM, danh sách liên kết lưu từng phần tử trong một `Node` cấp phát động. Mỗi `Node` chứa 2 thành phần:
  1. `data`: Dữ liệu của nút.
  2. `next`: Con trỏ trỏ tới nút tiếp theo (hoặc `nullptr` nếu là nút cuối cùng).
- **Ưu điểm:** Chèn/xóa phần tử tại vị trí đã có con trỏ mất $O(1)$ và không cần biết trước kích thước tối đa.
- **Nhược điểm:** Không thể truy cập ngẫu nhiên theo chỉ số $O(1)$ như mảng; phải duyệt tuần tự từ `head`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Định nghĩa Node):** Tạo `struct Node` với trường `int data` và `Node* next`.
2. **Bước 2 (Tạo và nối các nút):** Cấp phát các nút `head`, `second`, `third` bằng toán tử `new` và gán `head->next = second`, `second->next = third`, `third->next = nullptr`.
3. **Bước 3 (Duyệt và đếm độ dài):** Khởi tạo `current = head`, lặp khi `current != nullptr`, đọc `current->data`, tăng biến đếm rồi di chuyển `current = current->next`.
4. **Bước 4 (Tìm kiếm tuyến tính):** Duyệt từ `head`, nếu gặp `current->data == target` thì trả về `true`; nếu đi hết danh sách mà không thấy thì trả về `false`.
5. **Bước 5 (Giải phóng bộ nhớ):** Lặp qua từng nút, lưu tạm nút hiện tại, tiến `head = head->next` rồi `delete temp` để tránh rò rỉ bộ nhớ (memory leak).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - Duyệt danh sách, đếm độ dài, tìm kiếm, giải phóng toàn bộ: $O(n)$, với $n$ là số nút trong danh sách.
  - Truy cập nút đầu `head`: $O(1)$.
- **Độ phức tạp không gian:** $O(n)$ để lưu trữ $n$ nút trên heap; các thao tác duyệt/tìm kiếm/đếm chỉ tốn $O(1)$ bộ nhớ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách 3 nút chuẩn | `10 -> 20 -> 30`, tìm `20` và `99` | `[10, 20, 30]`, `len=3`, `has20=1`, `has99=0` |
| 2 | Danh sách chỉ có 1 nút | `-7 -> nullptr`, tìm `-7` | `[-7]`, `len=1`, `hasNeg7=1` |
| 3 | Danh sách rỗng | `nullptr`, tìm `10` | `[]`, `len=0`, `has10=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

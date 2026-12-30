# Bài 144: Pop operation in linked list (Thao tác Pop trong danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_144_pop_operation_in_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn (Singly Linked List) với con trỏ đầu `head`. Hãy cài đặt thao tác `pop(head)`:
- **Input:** Con trỏ tham chiếu tới node đầu tiên `head` của danh sách liên kết đơn.
- **Output:** Trả về giá trị (`data`) của node đầu tiên, đồng thời xóa node đó khỏi danh sách (giải phóng bộ nhớ) và cập nhật `head` trỏ sang node kế tiếp. Nếu danh sách rỗng (`head == nullptr`), báo lỗi bằng ngoại lệ `std::runtime_error`.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Cấu trúc dữ liệu sử dụng là **danh sách liên kết đơn** (`Node` gồm `data` và con trỏ `next`).
- Thao tác `pop` là phép toán ngược lại với `push` ở đầu danh sách (hoạt động theo nguyên lý ngăn xếp LIFO).
- Ta truyền `head` dưới dạng tham chiếu con trỏ (`Node*& head`) để hàm có thể thay đổi trực tiếp địa chỉ node đầu của danh sách bên ngoài.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu `head == nullptr` (danh sách rỗng) thì ném ngoại lệ `std::runtime_error` để tránh truy cập con trỏ null.
2. **Bước 2:** Lưu con trỏ `oldHead = head` và lưu giá trị `value = oldHead->data`.
3. **Bước 3:** Dịch chuyển con trỏ đầu danh sách sang node tiếp theo: `head = head->next`.
4. **Bước 4:** Giải phóng bộ nhớ của node cũ bằng `delete oldHead`.
5. **Bước 5:** Trả về giá trị `value`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(1)$ vì chỉ thao tác trực tiếp trên con trỏ `head`, không cần duyệt qua các phần tử còn lại.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ dùng một biến con trỏ tạm `oldHead` và biến `value`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Pop danh sách nhiều phần tử | `[10 -> 20 -> 30 -> 40]` | `popped=10`, danh sách còn `[20 -> 30 -> 40]` |
| 2 | Pop danh sách có 1 phần tử (âm) | `[-5]` | `popped=-5`, danh sách còn `[]` |
| 3 | Pop liên tiếp tới rỗng rồi pop tiếp | `[1 -> 2]`, pop 3 lần | `p1=1, p2=2`, lần 3 ném `std::runtime_error` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

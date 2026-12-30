# Bài 182: Stack Implementation using Linked List (Cài đặt Ngăn xếp bằng Danh sách liên kết)

- **Tuần:** Tuần 5 — Stack (Chủ đề liên quan: Linked List, Stack)
- **Thư mục:** `_182_stack_implementation_using_linked_list_tuan_5_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Ngăn xếp (Stack)** hoạt động theo nguyên tắc **LIFO (Last-In, First-Out)** bằng cách sử dụng **Danh sách liên kết đơn (Singly Linked List)**. Lớp `LinkedStack` cần hỗ trợ đầy đủ các thao tác chuẩn:
- `push(x)`: Thêm phần tử `x` vào đỉnh ngăn xếp.
- `pop()`: Lấy và xóa phần tử tại đỉnh ngăn xếp (ném ngoại lệ `std::underflow_error` nếu rỗng).
- `peek()`: Xem giá trị phần tử tại đỉnh ngăn xếp mà không xóa (ném ngoại lệ nếu rỗng).
- `isEmpty()` và `size()`: Kiểm tra rỗng và trả về số phần tử hiện tại.
- Quản lý bộ nhớ an toàn theo chuẩn C++11 (Destructor, Copy Constructor, Copy Assignment Operator).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Mỗi phần tử trong Stack được lưu trong một `Node` gồm trường dữ liệu `data` và con trỏ `next` trỏ tới phần tử nằm ngay bên dưới nó.
- Ta chọn **đầu danh sách (`head_`) làm đỉnh của Stack** để cả hai thao tác thêm (`push`) và xóa (`pop`) đều thực hiện trực tiếp tại `head_` với độ phức tạp $O(1)$, không cần duyệt danh sách.
- Biến `count_` được duy trì để truy vấn `size()` trong $O(1)$.

## 3. Các bước thực hiện giải thuật
1. **Khởi tạo:** Đặt `head_ = nullptr` và `count_ = 0`.
2. **`push(x)`:** Tạo nút mới `new Node(x, head_)`, cập nhật `head_` trỏ vào nút mới này, tăng `count_` lên 1.
3. **`peek()`:** Nếu `isEmpty()` thì ném `std::underflow_error`; ngược lại trả về `head_->data`.
4. **`pop()`:**
   - Nếu `isEmpty()` thì ném `std::underflow_error`.
   - Lưu con trỏ `temp = head_` và giá trị `val = temp->data`.
   - Dịch `head_ = head_->next`, giải phóng bộ nhớ `delete temp`, giảm `count_` đi 1 và trả về `val`.
5. **Hủy & Sao chép sâu:** Trong `~LinkedStack()` giải phóng toàn bộ nút từ `head_` đến hết; trong Copy Constructor sao chép đúng thứ tự các phần tử để hai đối tượng độc lập bộ nhớ.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(1)$ cho mọi thao tác cơ bản (`push`, `pop`, `peek`, `isEmpty`, `size`). Sao chép sâu hoặc hủy toàn bộ ngăn xếp tốn $O(N)$.
- **Độ phức tạp không gian:** $O(N)$ với $N$ là số lượng phần tử đang có trong Stack (cấp phát động linh hoạt theo số phần tử, không bị giới hạn kích thước cố định như mảng tĩnh).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Các thao tác cơ bản `push`, `peek`, `pop` | `push(10), push(20), push(30)` rồi `pop` hết | Thứ tự pop: `[30, 20, 10]`, `empty = 1` |
| 2 | Trường hợp biên: underflow khi rỗng & 1 phần tử | `pop`/`peek` lúc rỗng, sau đó `push(99) -> peek -> pop` | Bắt `underflow_error` cả 2 lần, pop ra `99`, `empty = 1` |
| 3 | Thao tác xen kẽ số âm, số 0, trùng lặp & deep copy | `push(-5), push(0), pop(), push(-5), push(100)` | Bản gốc & bản sao đều pop ra `[100, -5, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

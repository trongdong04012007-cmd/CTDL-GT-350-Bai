# Bài 205: Queue Implementation using Linked List (Cài đặt Hàng đợi bằng Danh sách liên kết)

- **Tuần:** Tuần 6 — Queue (Linked List, Queue)
- **Thư mục:** `_205_queue_implementation_using_linked_list_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Hàng đợi (Queue)** hoạt động theo nguyên tắc **FIFO (First In, First Out — Vào trước, Ra trước)** sử dụng **Danh sách liên kết đơn (Singly Linked List)** với đầy đủ các thao tác cơ bản:
- `enqueue(value)`: thêm phần tử vào cuối hàng đợi.
- `dequeue()`: lấy và xóa phần tử ở đầu hàng đợi (ném ngoại lệ `std::underflow_error` nếu rỗng).
- `front()`: xem giá trị phần tử đầu hàng đợi mà không xóa.
- `isEmpty()`, `size()`, `clear()`, cùng hàm hủy, hàm tạo sao chép (copy constructor) và toán tử gán (copy assignment) an toàn bộ nhớ.

- **Đầu vào (Input):** Chuỗi các thao tác thêm, xem, xóa, sao chép trên hàng đợi.
- **Đầu ra (Output):** Kết quả trả về theo đúng thứ tự FIFO, kích thước và trạng thái rỗng/ngoại lệ tương ứng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Hàng đợi cần thêm phần tử ở cuối (rear) và xóa phần tử ở đầu (front) trong thời gian hằng số $O(1)$.
- Nếu dùng danh sách liên kết đơn chỉ có 1 con trỏ đầu thì `enqueue` ở cuối sẽ mất $O(N)$. Do đó ta duy trì đồng thời **hai con trỏ**:
  - `frontNode`: trỏ tới nút đầu tiên (nơi thực hiện `dequeue` và `front`).
  - `rearNode`: trỏ tới nút cuối cùng (nơi thực hiện `enqueue`).
  - Biến `count`: lưu số phần tử hiện tại giúp `size()` đạt $O(1)$.
- Đặc biệt lưu ý: khi `dequeue()` phần tử cuối cùng làm `frontNode` trở thành `nullptr`, bắt buộc phải đặt lại `rearNode = nullptr` để tránh con trỏ treo (dangling pointer) cho lần `enqueue()` tiếp theo.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Đặt `frontNode = nullptr`, `rearNode = nullptr`, `count = 0`.
2. **Bước 2 (`enqueue`):** Cấp phát nút mới `newNode`. Nếu `rearNode == nullptr` (hàng đợi rỗng), gán cả `frontNode` và `rearNode` trỏ tới `newNode`; ngược lại nối `rearNode->next = newNode` và cập nhật `rearNode = newNode`. Tăng `count`.
3. **Bước 3 (`dequeue`):** Nếu `isEmpty()`, ném `std::underflow_error`. Lưu lại giá trị `frontNode->data`, dịch `frontNode = frontNode->next`. Nếu `frontNode == nullptr`, gán `rearNode = nullptr`. Giải phóng nút cũ, giảm `count` và trả về giá trị.
4. **Bước 4 (`front`):** Nếu `isEmpty()`, ném `std::underflow_error`; ngược lại trả về `frontNode->data`.
5. **Bước 5 (`clear` & Quản lý bộ nhớ):** Lặp xóa từng nút từ `frontNode` đến hết để giải phóng hoàn toàn bộ nhớ động trong destructor và copy assignment.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `enqueue`, `dequeue`, `front`, `isEmpty`, `size`: **$O(1)$**.
  - `clear`, copy constructor, copy assignment, destructor: **$O(N)$** với $N$ là số phần tử hiện có.
- **Độ phức tạp không gian:** **$O(N)$** để lưu $N$ nút trong danh sách liên kết.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Thao tác FIFO cơ bản | `enqueue(10), enqueue(20), enqueue(30)` rồi `front()` và `dequeue()` 3 lần | `front = 10`, `size = 3`, `dequeued = [10, 20, 30]`, `isEmpty = true` |
| 2 | Hàng đợi rỗng và tái sử dụng sau khi làm rỗng | `dequeue()` / `front()` khi rỗng; `enqueue(99) -> dequeue() -> enqueue(-5), enqueue(42)` | Ném `underflow_error` cho cả 2; `reused = [-5, 42]` |
| 3 | Sao chép độc lập và kiểm thử 1000 phần tử | Đẩy `0..999`, copy sang `copied` & gán sang `assigned`, `dequeue()` ở bản gốc | `original.front() = 1`, `assigned` xuất đủ `0..999` và rỗng sau đó |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

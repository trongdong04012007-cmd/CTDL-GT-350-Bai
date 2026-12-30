# Bài 212: Queue Implementation (Cài đặt cấu trúc dữ liệu Hàng đợi)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_212_queue_implementation_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt cấu trúc dữ liệu **Hàng đợi (Queue)** hoạt động theo nguyên tắc **FIFO (First-In, First-Out — vào trước ra trước)** hỗ trợ đầy đủ các thao tác cơ bản:
- `enqueue(value)`: thêm phần tử vào cuối hàng đợi.
- `dequeue(outValue)`: lấy và loại bỏ phần tử ở đầu hàng đợi.
- `peek(outValue)`: xem giá trị phần tử ở đầu hàng đợi mà không xóa.
- `isEmpty()`, `isFull()`, `size()`, `capacity()`: kiểm tra trạng thái và kích thước hàng đợi.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Ý tưởng:** Nếu dùng mảng tuyến tính thông thường, khi `dequeue` nhiều lần sẽ gây lãng phí vùng nhớ đầu mảng hoặc tốn $O(n)$ để dịch chuyển phần tử. Vì vậy ta sử dụng kỹ thuật **Hàng đợi vòng (Circular Queue)** bằng phép toán chia lấy dư (`% capacity`) để tái sử dụng các ô trống ở đầu mảng, đảm bảo mọi thao tác đều chạy trong $O(1)$.
- **Cấu trúc dữ liệu:** Lớp `CircularQueue` sử dụng mảng `std::vector<int> data` kích thước cố định `cap`, kết hợp chỉ số đầu `head`, chỉ số cuối `tail` và biến đếm số phần tử hiện tại `count`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Cấp phát mảng `data` có kích thước `cap`, đặt `head = 0`, `tail = 0`, `count = 0`.
2. **Bước 2 (`enqueue`):** Kiểm tra `isFull()` (`count == cap`). Nếu đầy, trả về `false`. Ngược lại, gán `data[tail] = value`, cập nhật `tail = (tail + 1) % cap`, tăng `count` và trả về `true`.
3. **Bước 3 (`dequeue`):** Kiểm tra `isEmpty()` (`count == 0`). Nếu rỗng, trả về `false`. Ngược lại, lưu `outValue = data[head]`, cập nhật `head = (head + 1) % cap`, giảm `count` và trả về `true`.
4. **Bước 4 (`peek`):** Nếu rỗng trả về `false`; ngược lại trả về `data[head]` qua `outValue`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(1)$ cho tất cả các thao tác `enqueue`, `dequeue`, `peek`, `isEmpty`, `isFull`, `size`.
- **Độ phức tạp không gian:** $O(C)$ với $C$ là sức chứa (`capacity`) của hàng đợi.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Thao tác FIFO cơ bản | Sức chứa `4`: `enqueue(10, 20, 30)`, `peek`, `dequeue` 2 lần | Lấy ra `10, 20`, phần tử đầu còn lại là `30`, `size = 1` |
| 2 | Xoay vòng mảng & kiểm tra tràn | Sức chứa `3`: `enqueue(1,2,3)`, thử `enqueue(4)`, `dequeue` 2 lần, `enqueue(4,5)` | `enqueue(4)` lần đầu bị từ chối; sau xoay vòng lấy ra `[3, 4, 5]` |
| 3 | Biên sức chứa `1` và hàng đợi rỗng | Sức chứa `1`: thử `dequeue`/`peek` khi rỗng, `enqueue(99)`, thử `enqueue(100)`, `dequeue` | Từ chối underflow & overflow, lấy ra `99` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

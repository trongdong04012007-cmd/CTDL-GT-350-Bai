# Bài 139: Linked List Implementation | Part 1 (Cài đặt Danh sách liên kết | Phần 1)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_139_linked_list_implementation_part_1_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cài đặt nền tảng danh sách liên kết đơn (Phần 1) với các thao tác khởi tạo và chèn phần tử cơ bản theo cách tiếp cận trực tiếp trên cấu trúc `Node` và con trỏ `head`.

- **Đầu vào (Input):** Dãy khóa ban đầu (từ `std::vector<int>`) cùng các thao tác chèn đầu (`pushFront`), chèn cuối (`pushBack`) và chèn sau một nút xác định (`insertAfter`).
- **Đầu ra (Output):** Danh sách liên kết đơn phản ánh đúng thứ tự sau khi thực hiện các thao tác chèn.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc `Node`:** Mỗi nút lưu `int data` và `Node* next`.
- **Truyền tham chiếu con trỏ `Node*& head`:** Khi chèn vào đầu danh sách hoặc chèn vào danh sách đang rỗng, địa chỉ nút đầu tiên bị thay đổi, do đó hàm nhận tham chiếu tới con trỏ `head` để cập nhật trực tiếp cho bên gọi.
- **Duy trì con trỏ đuôi `tail` khi dựng hàng loạt (`constructList`):** Thay vì mỗi lần chèn cuối lại duyệt từ đầu mất $O(n^2)$ cho $n$ phần tử, hàm `constructList` giữ con trỏ `tail` để nối từng phần tử mới trong $O(1)$, đạt tổng thời gian $O(n)$.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (`constructList`):** Duyệt mảng đầu vào; nếu danh sách rỗng thì đặt cả `head` và `tail` trỏ vào nút mới, ngược lại nối `tail->next = newNode` và cập nhật `tail = newNode`.
2. **Bước 2 (`pushFront`):** Cấp phát `newNode`, gán `newNode->next = head`, rồi cập nhật `head = newNode`.
3. **Bước 3 (`pushBack`):** Nếu `head == nullptr` thì gán `head = newNode`; ngược lại duyệt đến nút cuối có `curr->next == nullptr` và nối `curr->next = newNode`.
4. **Bước 4 (`insertAfter`):** Kiểm tra `prevNode != nullptr`, gán `newNode->next = prevNode->next` rồi gán `prevNode->next = newNode`.
5. **Bước 5 (`freeList`):** Duyệt từ đầu đến cuối giải phóng từng nút và gán `head = nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `pushFront` và `insertAfter`: $O(1)$.
  - `pushBack`: $O(n)$ (do duyệt tìm nút cuối).
  - `constructList`: $O(n)$ cho mảng kích thước $n$.
- **Độ phức tạp không gian:** $O(n)$ cho $n$ nút được cấp phát trên heap; mỗi thao tác đơn lẻ dùng $O(1)$ không gian phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Dựng từ mảng rồi chèn đầu, cuối, giữa | `[2, 4, 6]` + `pushFront(1)` + `pushBack(8)` + `insertAfter(2, 3)` | `[1, 2, 3, 4, 6, 8]` |
| 2 | Thao tác trên danh sách rỗng | `[]` + `pushBack(100)` + `pushFront(50)` | `[50, 100]` |
| 3 | Chèn sau `nullptr` và giá trị âm/trùng | `[-5, -5, 0]` + `insertAfter(null, 99)` + `pushBack(-5)` | `[-5, -5, 0, -5]`, `invalidInsert=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

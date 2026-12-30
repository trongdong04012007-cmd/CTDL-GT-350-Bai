# Bài 141: Static Linked List in C (Danh sách liên kết tĩnh)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_141_static_linked_list_in_c_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11, chuyển thể chuẩn xác từ cài đặt tĩnh trong C)

## 1. Mô tả bài toán
Cài đặt **Danh sách liên kết tĩnh (Static Linked List / Cursor-based Linked List)** hoàn toàn không sử dụng cấp phát bộ nhớ động (`malloc`/`new`), thay vào đó dùng một mảng tĩnh cố định kích thước `MAX_CAP` để lưu trữ các nút và mô phỏng con trỏ bằng chỉ số mảng (`int next`).

> **Ghi chú:** Tên bài gốc nhắc tới ngôn ngữ C ("Static Linked List in C"). Phiên bản này được cài đặt bằng C++11 thuần với lớp template `StaticLinkedList<MAX_CAP>` giữ nguyên bản chất bộ nhớ tĩnh của C (không cấp phát heap).

- **Đầu vào (Input):** Dung lượng tối đa `MAX_CAP` và chuỗi các thao tác chèn (`pushFront`, `pushBack`, `insertAt`) / xóa (`removeValue`).
- **Đầu ra (Output):** Trạng thái các phần tử theo thứ tự liên kết và khả năng tái sử dụng các ô nhớ đã giải phóng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Mảng tĩnh `pool_[MAX_CAP]`:** Mỗi phần tử `Node` gồm `int data` và `int next` (trong đó `-1` đóng vai trò tương đương `NULL`).
- **Quản lý danh sách ô trống (Free List):** Duy trì chỉ số `freeHead_` trỏ tới đầu chuỗi các ô nhớ chưa dùng. Ban đầu `pool_[0] -> pool_[1] -> ... -> pool_[MAX_CAP - 1] -> -1`.
  - Khi cần cấp phát nút mới (`allocateNode`): lấy chỉ số ở `freeHead_` và đẩy `freeHead_` sang `pool_[freeHead_].next` trong $O(1)$.
  - Khi xóa nút (`freeNode`): đưa chỉ số vừa xóa quay lại đầu danh sách `freeHead_` trong $O(1)$ để tái sử dụng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo):** Đặt `head_ = -1`, `freeHead_ = 0`, `size_ = 0`, nối toàn bộ mảng `pool_` thành danh sách các ô trống liên tiếp.
2. **Bước 2 (Cấp phát/Thu hồi ô nhớ):** Viết `allocateNode(val)` trả về `-1` nếu mảng đầy (`freeHead_ == -1`), ngược lại trả về chỉ số trống; `freeNode(idx)` móc lại `idx` vào `freeHead_`.
3. **Bước 3 (Chèn phần tử):** `pushFront` gán `pool_[idx].next = head_` và cập nhật `head_ = idx`; `pushBack` và `insertAt` duyệt theo chỉ số `pool_[curr].next` để nối nút mới.
4. **Bước 4 (Xóa phần tử):** `removeValue(val)` tìm nút có giá trị khớp, đổi liên kết `next` của nút trước bỏ qua nút cần xóa rồi gọi `freeNode(target)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `allocateNode`, `freeNode`, `pushFront`: $O(1)$.
  - `pushBack`, `insertAt`, `removeValue`, `toVector`: $O(n)$, với $n \le \text{MAX\_CAP}$.
- **Độ phức tạp không gian:** $O(\text{MAX\_CAP})$ bộ nhớ tĩnh cố định (không tốn chi phí cấp phát/thu hồi heap).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn đầu, cuối, giữa trên mảng tĩnh | `pushBack(10, 30)`, `pushFront(5)`, `insertAt(2, 20)` | `[5, 10, 20, 30]` |
| 2 | Đầy dung lượng và tái sử dụng ô trống | `cap=4` đầy `[1,2,3,4]`, từ chối `5`, `removeValue(2)`, `pushFront(99)` | `[99, 1, 3, 4]` |
| 3 | Danh sách rỗng và xóa nút duy nhất | Thao tác rỗng, `pushFront(-42)` rồi `removeValue(-42)` | `[]`, `size=0` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

# Bài 158: Find K’th node from the end in a linked list (Tìm nút thứ k từ cuối danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_158_find_kth_node_from_the_end_in_a_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn có $n$ nút và một số nguyên dương $k$ (đánh số từ 1 tính từ cuối danh sách, tức $k = 1$ là nút cuối cùng). Hãy tìm và trả về con trỏ tới nút thứ $k$ từ cuối danh sách chỉ trong một lần duyệt. Nếu $k \le 0$ hoặc $k > n$, trả về `nullptr`.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn và số nguyên `k`.
- **Đầu ra (Output):** Con trỏ tới nút thứ `k` từ cuối danh sách (hoặc `nullptr` nếu không hợp lệ).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`).
- **Ý tưởng:** Sử dụng **hai con trỏ nhanh - chậm (Fast & Slow Pointers)** để giữ một khoảng cách cố định đúng bằng $k$ nút giữa `fast` và `slow`. Khi `fast` tiến tới `nullptr` (vượt qua nút cuối), `slow` sẽ nằm chính xác ở nút thứ $k$ tính từ cuối danh sách, nhờ đó không cần duyệt hai lần để đếm độ dài.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra điều kiện biên: nếu `head == nullptr` hoặc `k <= 0`, trả về `nullptr`.
2. **Bước 2:** Khởi tạo hai con trỏ `fast = head` và `slow = head`.
3. **Bước 3:** Di chuyển `fast` tiến trước `k` bước:
   - Nếu trong lúc di chuyển mà `fast == nullptr` trước khi đủ `k` bước, chứng tỏ $k > n$; trả về `nullptr`.
4. **Bước 4:** Dịch chuyển đồng thời cả `fast` và `slow` mỗi lần 1 nút trong khi `fast != nullptr`.
5. **Bước 5:** Khi `fast == nullptr`, trả về `slow`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của danh sách, chỉ cần một lần duyệt duy nhất.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ dùng hai con trỏ phụ `fast` và `slow`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Phần tử ở giữa danh sách | `List = [1, 2, 3, 4, 5], k = 3` | `3` |
| 2 | Phần tử cuối cùng (k = 1), có số âm | `List = [-10, 0, 25, 25], k = 1` | `25` |
| 3 | Phần tử đầu tiên (k = độ dài) | `List = [-10, 0, 25, 25], k = 4` | `-10` |
| 4 | k lớn hơn độ dài danh sách | `List = [1, 2, 3], k = 5` | `nullptr` |
| 5 | Danh sách rỗng | `List = [], k = 1` | `nullptr` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

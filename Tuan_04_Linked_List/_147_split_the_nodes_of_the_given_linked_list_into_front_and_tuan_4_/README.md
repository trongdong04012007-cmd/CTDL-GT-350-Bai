# Bài 147: Split the nodes of the given linked list into front and back halves (Tách danh sách liên kết thành nửa trước và nửa sau)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_147_split_the_nodes_of_the_given_linked_list_into_front_and_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn, hãy chia các node của danh sách thành hai danh sách con: nửa đầu (`front`) và nửa sau (`back`). Quy ước: nếu số phần tử là lẻ, phần tử dư ở chính giữa sẽ thuộc về danh sách `front`.
- **Input:** Con trỏ đầu `source` của danh sách liên kết đơn.
- **Output:** Hai con trỏ tham chiếu `frontRef` và `backRef` trỏ tới hai nửa danh sách tương ứng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Sử dụng kỹ thuật **hai con trỏ nhanh và chậm (Slow & Fast Pointers / Tortoise and Hare)** để tìm chính xác điểm ngắt giữa danh sách chỉ trong **1 lần duyệt** mà không cần đếm trước tổng số node.
- Khởi tạo `slow = source` và `fast = source->next`. Với mỗi bước `slow` tiến 1 node, `fast` tiến 2 node. Nhờ `fast` đi trước 1 bước ngay từ đầu, khi `fast` chạm cuối danh sách, `slow` luôn dừng ở cuối nửa đầu (`front`).

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Trường hợp biên):** Nếu `source == nullptr` hoặc `source->next == nullptr` (0 hoặc 1 phần tử), gán `frontRef = source`, `backRef = nullptr` và kết thúc.
2. **Bước 2 (Khởi tạo):** Đặt `slow = source` và `fast = source->next`.
3. **Bước 3 (Duyệt tìm điểm chia):** Trong khi `fast != nullptr`:
   - Tiến `fast = fast->next`.
   - Nếu `fast != nullptr`, tiếp tục tiến `slow = slow->next` và `fast = fast->next`.
4. **Bước 4 (Cắt danh sách):** Gán `frontRef = source`, `backRef = slow->next`, sau đó ngắt liên kết bằng `slow->next = nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong danh sách (chỉ duyệt đúng một lượt qua danh sách).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng hai con trỏ `slow` và `fast`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Số lượng phần tử lẻ (5 node) | `[2 -> 3 -> 5 -> 7 -> 11]` | `front=[2 -> 3 -> 5], back=[7 -> 11]` |
| 2 | Số lượng phần tử chẵn (4 node) | `[1 -> 2 -> 3 -> 4]` | `front=[1 -> 2], back=[3 -> 4]` |
| 3 | Danh sách rỗng và 1 phần tử | `[]` và `[99]` | `([], [])` và `([99], [])` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

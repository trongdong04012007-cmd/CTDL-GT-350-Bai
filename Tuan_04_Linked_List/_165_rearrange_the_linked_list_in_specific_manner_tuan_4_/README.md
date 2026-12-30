# Bài 165: Rearrange the linked list in specific manner (Sắp xếp lại danh sách liên kết xen kẽ từ hai đầu)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_165_rearrange_the_linked_list_in_specific_manner_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn dạng $L_0 \to L_1 \to L_2 \to \dots \to L_{n-1} \to L_n$. Hãy sắp xếp lại danh sách tại chỗ theo thứ tự xen kẽ từ hai đầu vào giữa:
$$L_0 \to L_n \to L_1 \to L_{n-1} \to L_2 \to L_{n-2} \to \dots$$

Ví dụ: `1 -> 2 -> 3 -> 4 -> 5 -> 6` trở thành `1 -> 6 -> 2 -> 5 -> 3 -> 4`.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Đầu ra:** Con trỏ đầu `head` sau khi sắp xếp lại tại chỗ (không thay đổi giá trị bên trong node mà chỉ đổi liên kết `next`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng:**
  - Danh sách liên kết đơn không hỗ trợ đi ngược từ cuối về đầu.
  - Vì vậy, ta chia bài toán thành 3 bước chuẩn:
    1. Tìm trung điểm của danh sách bằng kỹ thuật 2 con trỏ nhanh - chậm (`slow`, `fast`).
    2. Tách nửa sau ra khỏi nửa đầu và **đảo ngược** nửa sau.
    3. Trộn xen kẽ từng node của nửa đầu với từng node của nửa sau đã đảo ngược.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu danh sách có ít hơn 3 node (`head == nullptr || head->next == nullptr || head->next->next == nullptr`), trả về `head`.
2. **Bước 2:** Dùng `slow = head`, `fast = head`. Lặp khi `fast->next != nullptr && fast->next->next != nullptr`: `slow = slow->next`, `fast = fast->next->next`.
3. **Bước 3:** Đảo ngược phần danh sách bắt đầu từ `slow->next` thành `second`, sau đó cắt đôi danh sách bằng `slow->next = nullptr`.
4. **Bước 4:** Khởi tạo `first = head`. Lặp khi `second != nullptr`:
   - Lưu `nextFirst = first->next`, `nextSecond = second->next`.
   - Nối `first->next = second` và `second->next = nextFirst`.
   - Tiến `first = nextFirst`, `second = nextSecond`.
5. **Bước 5:** Trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của danh sách (tìm trung điểm $O(n)$, đảo ngược $O(n)$, trộn xen kẽ $O(n)$).
- **Độ phức tạp không gian:** $O(1)$ không gian phụ do toàn bộ thao tác thực hiện tại chỗ bằng con trỏ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách độ dài chẵn | `[1, 2, 3, 4, 5, 6]` | `[1, 6, 2, 5, 3, 4]` |
| 2 | Danh sách độ dài lẻ | `[1, 2, 3, 4, 5]` | `[1, 5, 2, 4, 3]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách 1 phần tử | `[7]` | `[7]` |
| 5 | Danh sách 2 phần tử | `[10, 20]` | `[10, 20]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

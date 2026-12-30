# Bài 155: Reverse linked list | Part 1 (Iterative Solution) (Đảo ngược danh sách liên kết — Phần 1: Giải pháp lặp)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_155_reverse_linked_list_part_1_iterative_solution_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn với con trỏ đầu `head`. Hãy đảo ngược thứ tự các nút trong danh sách tại chỗ (`in-place`) bằng phương pháp lặp (không dùng đệ quy) và trả về con trỏ đầu mới.

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ đầu của danh sách sau khi đã đảo ngược.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`), sử dụng 3 con trỏ phụ `prev`, `curr`, `nextTemp`.
- **Ý tưởng:** Duyệt tuyến tính từ đầu đến cuối danh sách. Tại mỗi nút `curr`, trước khi đổi hướng con trỏ `curr->next` trỏ ngược về `prev`, ta phải lưu lại `curr->next` vào `nextTemp` để không bị mất phần còn lại của danh sách. Sau đó tịnh tiến đồng thời `prev` và `curr` lên một bước.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `prev = nullptr` và `curr = head`.
2. **Bước 2:** Lặp trong khi `curr != nullptr`:
   - Lưu nút tiếp theo: `nextTemp = curr->next`.
   - Đảo chiều liên kết: `curr->next = prev`.
   - Dịch con trỏ: `prev = curr` và `curr = nextTemp`.
3. **Bước 3:** Khi `curr == nullptr`, `prev` chính là nút đầu mới của danh sách đã đảo ngược; trả về `prev`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của danh sách, vì mỗi nút chỉ được thăm và đổi chiều con trỏ đúng một lần.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng cố định 3 biến con trỏ phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách nhiều phần tử | `[1, 2, 3, 4, 5, 6]` | `[6, 5, 4, 3, 2, 1]` |
| 2 | Danh sách 1 phần tử | `[42]` | `[42]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách có số âm và trùng lặp | `[-5, 0, -5, 10]` | `[10, -5, 0, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

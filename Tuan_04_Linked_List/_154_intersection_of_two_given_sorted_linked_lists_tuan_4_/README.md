# Bài 154: Intersection of two given sorted linked lists (Giao của hai danh sách liên kết đã sắp xếp)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_154_intersection_of_two_given_sorted_linked_lists_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai danh sách liên kết đơn đều đã được sắp xếp theo thứ tự tăng dần. Hãy tạo một danh sách liên kết mới biểu diễn phần giao (các phần tử xuất hiện ở cả hai danh sách, bảo toàn thứ tự tăng dần và số lần trùng khớp tương ứng). Không làm thay đổi hai danh sách ban đầu.

- **Đầu vào (Input):** Hai con trỏ đầu `a` và `b` của hai danh sách liên kết đã sắp xếp tăng dần.
- **Đầu ra (Output):** Con trỏ đầu của danh sách liên kết mới chứa giao của hai danh sách.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`), kết hợp nút giả (`dummy node`) để nối các nút chung vào cuối kết quả trong $O(1)$.
- **Ý tưởng:** Tận dụng tính chất đã sắp xếp bằng kỹ thuật **hai con trỏ (Two Pointers)**. Nếu giá trị tại `a` nhỏ hơn `b`, `a` chắc chắn không thể khớp với phần tử hiện tại hay các phần tử sau của `b`, nên tiến `a`. Tương tự nếu `b->data < a->data` thì tiến `b`. Khi bằng nhau, ghi nhận phần tử vào kết quả và tiến đồng thời cả `a` và `b`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `dummy(0)` và `tail = &dummy`.
2. **Bước 2:** Duyệt đồng thời trong khi `a != nullptr && b != nullptr`:
   - Nếu `a->data == b->data`: tạo nút mới mang giá trị `a->data`, nối vào `tail->next`, cập nhật `tail`, rồi dịch cả `a = a->next` và `b = b->next`.
   - Ngược lại, nếu `a->data < b->data`: dịch `a = a->next`.
   - Ngược lại (`b->data < a->data`): dịch `b = b->next`.
3. **Bước 3:** Khi một trong hai danh sách kết thúc, dừng vòng lặp và trả về `dummy.next`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(m + n)$ với $m, n$ là độ dài của hai danh sách, vì ở mỗi bước có ít nhất một con trỏ tiến lên một nút.
- **Độ phức tạp không gian:** $O(\min(m, n))$ để lưu các nút của danh sách giao mới (không gian phụ thuật toán là $O(1)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản | `List1 = [1, 2, 3, 4, 6]`, `List2 = [2, 4, 6, 8]` | `[2, 4, 6]` |
| 2 | Có số âm và phần tử trùng lặp | `List1 = [-10, -3, 0, 2, 2, 5]`, `List2 = [-3, 2, 2, 2, 9]` | `[-3, 2, 2]` |
| 3 | Không có phần tử chung | `List1 = [1, 3, 5]`, `List2 = [2, 4, 6]` | `[]` |
| 4 | Một danh sách rỗng | `List1 = []`, `List2 = [1, 2, 3]` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

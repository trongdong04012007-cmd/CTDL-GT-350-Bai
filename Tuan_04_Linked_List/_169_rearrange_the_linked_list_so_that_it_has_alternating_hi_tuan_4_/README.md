# Bài 169: Rearrange the linked list so that it has alternating high, low values (Sắp xếp lại danh sách liên kết theo dạng cao - thấp xen kẽ)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_169_rearrange_the_linked_list_so_that_it_has_alternating_hi_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn gồm các số nguyên. Hãy sắp xếp lại danh sách sao cho mọi node ở vị trí lẻ (tính theo chỉ số bắt đầu từ 0: vị trí $1, 3, 5, \dots$) đều lớn hơn hoặc bằng hai node liền kề trước và sau nó, tức là tạo thành dạng xen kẽ thấp - cao - thấp - cao ($a_0 \le a_1 \ge a_2 \le a_3 \ge a_4 \dots$).

- **Đầu vào (Input):** Con trỏ `head` của danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ `head` của danh sách đã được sắp xếp lại theo tính chất xen kẽ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Ta không cần sắp xếp toàn bộ danh sách (mất $O(N \log N)$), mà chỉ cần duyệt qua từng cặp 2 bước một trên **danh sách liên kết đơn**.
- Tại mỗi vị trí đỉnh tiềm năng `curr` (vị trí lẻ), ta đảm bảo `curr->data` là giá trị lớn nhất trong bộ ba `(prev, curr, curr->next)` bằng cách hoán đổi giá trị nếu cần.
- Việc hoán đổi với `curr->next` ở bước hiện tại sẽ tự động đẩy giá trị nhỏ hơn về `curr->next` (vị trí chẵn kế tiếp), chuẩn bị sẵn cho cặp tiếp theo mà không phá vỡ bất biến phía trước.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `head == nullptr` hoặc `head->next == nullptr`, trả về `head` ngay.
2. **Bước 2:** Khởi tạo hai con trỏ `prev = head` (vị trí chẵn) và `curr = head->next` (vị trí lẻ).
3. **Bước 3:** Lặp khi `curr != nullptr`:
   - Nếu `prev->data > curr->data`, hoán đổi `prev->data` và `curr->data` để `curr` lớn hơn hoặc bằng `prev`.
   - Nếu `curr->next != nullptr` và `curr->next->data > curr->data`, hoán đổi `curr->next->data` và `curr->data` để `curr` lớn hơn hoặc bằng `curr->next`.
   - Tiến hai bước: `prev = curr->next`. Nếu `prev == nullptr` thì dừng vòng lặp; ngược lại đặt `curr = prev->next`.
4. **Bước 4:** Trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong danh sách, vì vòng lặp chỉ duyệt tuyến tính một lần qua danh sách.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng một vài con trỏ phụ cố định, biến đổi trực tiếp tại chỗ (in-place).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Dãy tăng dần liên tiếp | `[1, 2, 3, 4, 5, 6, 7]` | `[1, 3, 2, 5, 4, 7, 6]` |
| 2 | Dãy hỗn hợp bất kỳ | `[9, 6, 8, 3, 7]` | `[6, 9, 3, 8, 7]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách 1 phần tử | `[10]` | `[10]` |
| 5 | Danh sách 2 phần tử giảm dần | `[5, -3]` | `[-3, 5]` |
| 6 | Dãy có số âm và trùng lặp | `[-1, -5, 0, -5, 4, 2]` | `[-5, 0, -5, 4, -1, 2]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

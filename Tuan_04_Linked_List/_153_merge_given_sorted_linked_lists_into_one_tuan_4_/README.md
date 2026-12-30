# Bài 153: Merge given sorted linked lists into one (Trộn các danh sách liên kết đã sắp xếp thành một)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_153_merge_given_sorted_linked_lists_into_one_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho $k$ danh sách liên kết đơn mà mỗi danh sách đều đã được sắp xếp theo thứ tự tăng dần. Hãy trộn tất cả các danh sách đó thành một danh sách liên kết đơn duy nhất cũng được sắp xếp theo thứ tự tăng dần.

- **Đầu vào (Input):** Mảng gồm $k$ con trỏ đầu của các danh sách liên kết đã sắp xếp.
- **Đầu ra (Output):** Con trỏ đầu của danh sách liên kết duy nhất sau khi trộn theo thứ tự tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`), kết hợp nút giả (`dummy node`) để ghép nối các nút tại chỗ (`in-place`) mà không cần cấp phát thêm bộ nhớ cho nút mới.
- **Ý tưởng:**
  - Hàm `mergeTwoSorted(a, b)` trộn hai danh sách đã sắp xếp bằng kỹ thuật hai con trỏ trong thời gian tuyến tính $O(|a| + |b|)$ và không gian phụ $O(1)$.
  - Áp dụng **Chia để trị (Divide and Conquer)** theo từng cặp `(lists[i], lists[j])` từ hai đầu mảng thu hẹp dần về `lists[0]`. Sau mỗi vòng ghép cặp, số lượng danh sách giảm đi một nửa cho đến khi chỉ còn đúng một danh sách kết quả.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu mảng `lists` rỗng, trả về `nullptr`. Đặt `last = lists.size() - 1`.
2. **Bước 2:** Trong khi `last > 0`, ghép cặp từng đôi danh sách từ hai đầu (`i = 0`, `j = last`):
   - Gọi `lists[i] = mergeTwoSorted(lists[i], lists[j])`.
   - Tăng `i`, giảm `j`. Khi `i >= j`, cập nhật `last = j` để bắt đầu vòng trộn tiếp theo.
3. **Bước 3:** Trong `mergeTwoSorted(a, b)`:
   - Tạo nút giả `dummy(0)` và `tail = &dummy`.
   - So sánh `a->data` và `b->data`, nối nút có giá trị nhỏ hơn vào `tail->next`, tiến con trỏ tương ứng.
   - Khi một danh sách hết, nối phần còn lại của danh sách kia vào `tail->next` và trả về `dummy.next`.
4. **Bước 4:** Trả về `lists[0]`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N \log k)$ với $N$ là tổng số nút trong tất cả $k$ danh sách, vì có $\lceil \log_2 k \rceil$ vòng ghép cặp và mỗi vòng duyệt qua tối đa $N$ nút.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ (trộn tại chỗ bằng vòng lặp, không dùng đệ quy hay heap phụ trợ).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trộn 2 danh sách đã sắp xếp | `[[1, 3, 5], [2, 4, 6]]` | `[1, 2, 3, 4, 5, 6]` |
| 2 | Trộn 3 danh sách có số âm, trùng lặp, danh sách rỗng | `[[-5, 1, 7], [], [-5, 0, 7, 10]]` | `[-5, -5, 0, 1, 7, 7, 10]` |
| 3 | Tất cả danh sách đều rỗng | `[[], []]` | `[]` |
| 4 | Một danh sách gồm một phần tử | `[[42]]` | `[42]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

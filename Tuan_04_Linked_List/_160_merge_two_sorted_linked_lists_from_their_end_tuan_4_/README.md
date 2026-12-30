# Bài 160: Merge two sorted linked lists from their end (Trộn hai danh sách liên kết đã sắp xếp theo thứ tự ngược lại)

- **Tuần:** Tuần 4 — Linked List, Sorting
- **Thư mục:** `_160_merge_two_sorted_linked_lists_from_their_end_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai danh sách liên kết đơn `A` và `B` đã được sắp xếp theo thứ tự tăng dần. Hãy trộn hai danh sách này thành một danh sách liên kết duy nhất sao cho các phần tử trong danh sách kết quả được sắp xếp theo **thứ tự giảm dần** (tức là tương đương việc trộn từ cuối hai danh sách lên đầu), không tạo thêm node mới và không đảo ngược trước hai danh sách đầu vào.

- **Đầu vào:** Hai con trỏ đầu `a` và `b` của hai danh sách liên kết đơn đã sắp xếp tăng dần.
- **Đầu ra:** Con trỏ đầu `result` của danh sách liên kết sau khi trộn theo thứ tự giảm dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và con trỏ `next`).
- **Ý tưởng:**
  - Do cả hai danh sách đều đang tăng dần, phần tử nhỏ nhất hiện tại luôn nằm ở đầu của `a` hoặc `b`.
  - Nếu ta lần lượt lấy phần tử **nhỏ hơn** giữa đầu `a` và đầu `b`, rồi chèn vào **đầu** của danh sách kết quả (`result`), thì các phần tử nhỏ hơn sẽ bị đẩy dần về phía cuối danh sách kết quả, còn các phần tử lớn hơn được chèn sau sẽ nằm ở đầu.
  - Nhờ thao tác chèn đầu (tương tự đẩy vào stack), danh sách kết quả tự động có thứ tự giảm dần chỉ trong một lượt duyệt mà không cần đảo ngược danh sách trước hoặc sau khi trộn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo con trỏ `result = nullptr`.
2. **Bước 2:** Khi cả `a` và `b` đều khác `nullptr`:
   - So sánh `a->data` và `b->data`.
   - Nếu `a->data <= b->data`, lưu `nextA = a->next`, trỏ `a->next = result`, cập nhật `result = a`, rồi tiến `a = nextA`.
   - Ngược lại, lưu `nextB = b->next`, trỏ `b->next = result`, cập nhật `result = b`, rồi tiến `b = nextB`.
3. **Bước 3:** Khi một trong hai danh sách đã hết, duyệt phần còn lại của danh sách kia và tiếp tục tách từng node chèn vào đầu `result`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(m + n)$ với $m, n$ lần lượt là số phần tử của hai danh sách `A` và `B`, vì mỗi node được xét và đổi liên kết đúng 1 lần.
- **Độ phức tạp không gian:** $O(1)$ không gian phụ vì thuật toán chỉ tái sử dụng các node có sẵn và dùng một số lượng hằng số biến con trỏ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Trường hợp cơ bản hai danh sách khác độ dài | `A = [1, 3, 5]`, `B = [2, 6, 7, 10]` | `[10, 7, 6, 5, 3, 2, 1]` |
| 2 | Một danh sách rỗng | `A = []`, `B = [1, 4, 9]` | `[9, 4, 1]` |
| 3 | Cả hai danh sách rỗng | `A = []`, `B = []` | `[]` |
| 4 | Có số âm và giá trị trùng lặp | `A = [-5, -1, 2, 2]`, `B = [-3, 2, 8]` | `[8, 2, 2, 2, -1, -3, -5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

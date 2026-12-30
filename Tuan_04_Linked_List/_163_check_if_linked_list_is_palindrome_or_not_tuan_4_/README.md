# Bài 163: Check if linked list is palindrome or not (Kiểm tra danh sách liên kết có đối xứng hay không)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_163_check_if_linked_list_is_palindrome_or_not_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn chứa các số nguyên. Hãy kiểm tra xem danh sách có tạo thành một dãy đối xứng (palindrome — đọc từ trái sang phải giống từ phải sang trái) hay không.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Đầu ra:** Giá trị boolean `true` nếu danh sách đối xứng, ngược lại trả về `false` (và bảo toàn cấu trúc danh sách ban đầu sau khi kiểm tra).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng:**
  - Nếu dùng mảng phụ hay stack để lưu giá trị sẽ tốn $O(n)$ bộ nhớ phụ.
  - Để đạt không gian phụ $O(1)$, ta dùng kỹ thuật **hai con trỏ nhanh - chậm (Slow & Fast pointers)** tìm điểm giữa danh sách, sau đó **đảo ngược tại chỗ nửa sau**, so sánh từng cặp phần tử tương ứng giữa nửa đầu và nửa sau, rồi **đảo ngược lại nửa sau** để khôi phục danh sách gốc.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu danh sách rỗng hoặc chỉ có 1 node, trả về `true`.
2. **Bước 2:** Dùng `slow = head`, `fast = head`. Di chuyển `slow` mỗi lần 1 bước, `fast` mỗi lần 2 bước cho đến khi `fast->next == nullptr` hoặc `fast->next->next == nullptr`. Khi đó `slow` nằm ở cuối nửa đầu.
3. **Bước 3:** Đảo ngược danh sách bắt đầu từ `slow->next`, thu được `secondHalf`.
4. **Bước 4:** Duyệt song song `p1 = head` và `p2 = secondHalf` cho đến khi `p2 == nullptr`. Nếu có cặp `p1->data != p2->data`, đánh dấu `result = false` và dừng so sánh.
5. **Bước 5:** Khôi phục lại nửa sau bằng `slow->next = reverseList(secondHalf)` và trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số phần tử của danh sách (tìm trung điểm $O(n/2)$, đảo ngược $O(n/2)$, so sánh $O(n/2)$, khôi phục $O(n/2)$).
- **Độ phức tạp không gian:** $O(1)$ vì chỉ sử dụng các con trỏ tại chỗ, không cấp phát thêm mảng hay stack.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Palindrome độ dài lẻ | `[1, 2, 3, 2, 1]` | `true` |
| 2 | Palindrome độ dài chẵn | `[10, 20, 20, 10]` | `true` |
| 3 | Không đối xứng | `[1, 2, 3, 4, 1]` | `false` |
| 4 | Danh sách rỗng | `[]` | `true` |
| 5 | Danh sách 1 phần tử | `[7]` | `true` |
| 6 | Hai phần tử có số âm | `[-1, 1]` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

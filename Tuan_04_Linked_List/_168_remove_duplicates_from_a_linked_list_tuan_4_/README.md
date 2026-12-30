# Bài 168: Remove duplicates from a linked list (Loại bỏ các phần tử trùng lặp khỏi danh sách liên kết)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_168_remove_duplicates_from_a_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn chưa được sắp xếp chứa các số nguyên. Hãy viết hàm loại bỏ tất cả các node có giá trị trùng lặp sao cho mỗi giá trị chỉ xuất hiện đúng một lần (giữ nguyên thứ tự xuất hiện đầu tiên của các phần tử).

- **Đầu vào (Input):** Con trỏ `head` trỏ tới đầu danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ `head` của danh sách liên kết sau khi đã xóa các node trùng lặp và giải phóng bộ nhớ hợp lệ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Nếu duyệt hai vòng lặp lồng nhau để kiểm tra trùng lặp sẽ mất thời gian $O(N^2)$.
- Để đạt hiệu năng tối ưu $O(N)$, ta sử dụng bảng băm **`std::unordered_set<int>`** để ghi nhớ các giá trị đã xuất hiện trong quá trình duyệt từ đầu đến cuối danh sách.
- Kết hợp hai con trỏ `curr` (node đang xét) và `prev` (node đứng ngay trước `curr`) để dễ dàng ngắt liên kết và `delete` node bị trùng mà không làm đứt danh sách.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo tập hợp `seen` kiểu `std::unordered_set<int>`, con trỏ `curr = head` và `prev = nullptr`.
2. **Bước 2:** Lặp khi `curr != nullptr`:
   - Kiểm tra xem `curr->data` đã có trong `seen` hay chưa.
   - Nếu **đã có**: cập nhật `prev->next = curr->next`, giải phóng bộ nhớ `delete curr`, sau đó cho `curr = prev->next`.
   - Nếu **chưa có**: thêm `curr->data` vào `seen`, cập nhật `prev = curr` và tiến tới `curr = curr->next`.
3. **Bước 3:** Khi vòng lặp kết thúc, trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ trung bình, với $N$ là số lượng node trong danh sách. Mỗi node được duyệt đúng 1 lần và các thao tác tìm kiếm/chèn trên `unordered_set` mất $O(1)$ trung bình.
- **Độ phức tạp không gian:** $O(N)$ để lưu trữ tối đa $N$ giá trị phân biệt trong bảng băm `seen`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách có nhiều giá trị trùng lặp xen kẽ | `[5, 3, 4, 2, 5, 4, 1, 3]` | `[5, 3, 4, 2, 1]` |
| 2 | Tất cả các node mang cùng một giá trị | `[7, 7, 7, 7]` | `[7]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách có đúng 1 phần tử | `[42]` | `[42]` |
| 5 | Chứa số âm và số `0` bị trùng lặp | `[-2, 0, -2, 5, 0, -8, 5]` | `[-2, 0, 5, -8]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

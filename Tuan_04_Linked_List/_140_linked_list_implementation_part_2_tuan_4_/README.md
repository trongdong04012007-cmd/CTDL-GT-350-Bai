# Bài 140: Linked List Implementation | Part 2 (Cài đặt Danh sách liên kết | Phần 2)

- **Tuần:** Tuần 4 — Linked List (Chủ đề liên quan: Linked List)
- **Thư mục:** `_140_linked_list_implementation_part_2_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Mở rộng từ Phần 1, cài đặt hoàn chỉnh lớp `LinkedList` theo hướng đối tượng trong C++11, quản lý đồng thời cả con trỏ đầu (`head_`), con trỏ cuối (`tail_`) và kích thước (`size_`), hỗ trợ đầy đủ các thao tác chèn, xóa theo giá trị/vị trí, đảo ngược danh sách, sao chép sâu (deep copy) và tự động thu hồi bộ nhớ (RAII).

- **Đầu vào (Input):** Chuỗi các thao tác thêm (`pushFront`, `pushBack`, `insertAt`), xóa (`popFront`, `removeValue`, `removeAt`), đảo ngược (`reverse`) và sao chép danh sách.
- **Đầu ra (Output):** Trạng thái danh sách liên kết và kích thước chính xác sau từng thao tác, không rò rỉ bộ nhớ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Đóng gói bằng lớp `LinkedList`:** Che giấu con trỏ nội bộ `head_`, `tail_`, `size_` để đảm bảo tính toàn vẹn dữ liệu.
- **Tối ưu thao tác đầu/cuối:** Duy trì `tail_` giúp `pushBack` đạt $O(1)$ thay vì $O(n)$. Khi xóa phần tử cuối (`target == tail_`), cập nhật lại `tail_ = prev` (hoặc `nullptr` nếu danh sách rỗng).
- **Quy tắc bộ ba (Rule of Three) & Copy-and-Swap:** Cài đặt hàm hủy `~LinkedList()`, hàm tạo sao chép `LinkedList(const LinkedList&)` và toán tử gán `operator=` dùng kỹ thuật copy-and-swap để sao chép sâu an toàn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1 (Khởi tạo & Chèn):** `pushFront` và `pushBack` cập nhật cả `head_` và `tail_` khi danh sách đang rỗng; `insertAt(index, val)` duyệt đến vị trí `index - 1` để chèn nút mới.
2. **Bước 2 (Xóa phần tử):** `popFront` xóa nút đầu và đặt `tail_ = nullptr` nếu danh sách trở nên rỗng; `removeValue` và `removeAt` tìm nút liền trước `prev`, nối qua `target->next`, cập nhật `tail_` nếu xóa đúng nút cuối rồi `delete target`.
3. **Bước 3 (Đảo ngược tại chỗ):** `reverse()` gán `tail_ = head_`, dùng 3 con trỏ `prev`, `curr`, `nxt` đảo chiều từng liên kết `curr->next = prev`, cuối cùng gán `head_ = prev`.
4. **Bước 4 (Giải phóng & Sao chép):** `clear()` xóa lần lượt toàn bộ nút; copy constructor duyệt danh sách nguồn và gọi `pushBack` tạo bản sao độc lập.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:**
  - `pushFront`, `pushBack`, `popFront`, `size`, `empty`: $O(1)$.
  - `insertAt`, `removeValue`, `removeAt`, `reverse`, `clear`: $O(n)$.
- **Độ phức tạp không gian:** $O(n)$ cho $n$ nút lưu trữ; tất cả thao tác tại chỗ chỉ tốn $O(1)$ không gian phụ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chèn các vị trí và đảo ngược | `pushFront/Back/insertAt` tạo `[5,10,20,30,40]` rồi `reverse()` | `[40, 30, 20, 10, 5]` |
| 2 | Xóa theo giá trị, chỉ số, đầu và thêm lại cuối | `[1,2,3,4]` -> `remove(3)`, `popFront()`, `removeAt(1)`, `pushBack(9)` | `[2, 9]` |
| 3 | Danh sách rỗng và sao chép sâu | Kiểm tra rỗng, sao chép `[77]` rồi xóa bản gốc | Bản sao `[77]`, `origEmpty=1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

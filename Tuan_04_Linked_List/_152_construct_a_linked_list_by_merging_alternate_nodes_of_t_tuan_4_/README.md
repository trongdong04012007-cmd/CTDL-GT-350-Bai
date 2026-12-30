# Bài 152: Construct a linked list by merging alternate nodes of two given lists (Xây dựng danh sách liên kết bằng cách ghép xen kẽ các nút từ hai danh sách)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_152_construct_a_linked_list_by_merging_alternate_nodes_of_t_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai danh sách liên kết đơn `a` và `b`. Hãy xây dựng một danh sách liên kết mới bằng cách lấy xen kẽ từng nút từ danh sách thứ nhất và danh sách thứ hai (bắt đầu từ danh sách thứ nhất). Nếu một trong hai danh sách kết thúc sớm hơn, các nút còn lại của danh sách kia sẽ được nối vào cuối kết quả.

- **Đầu vào (Input):** Hai con trỏ đầu `a` và `b` của hai danh sách liên kết đơn.
- **Đầu ra (Output):** Con trỏ đầu của danh sách liên kết mới chứa các phần tử được ghép xen kẽ.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`) cùng kỹ thuật nút giả (`dummy node`) để đơn giản hóa thao tác thêm nút vào cuối mà không cần xử lý riêng trường hợp danh sách kết quả ban đầu rỗng.
- **Ý tưởng:** Duyệt đồng thời hai danh sách bằng hai con trỏ `a` và `b`. Tại mỗi vòng lặp, nếu `a` chưa rỗng thì sao chép giá trị của `a` vào cuối danh sách kết quả và dịch `a` sang nút kế tiếp; tương tự, nếu `b` chưa rỗng thì sao chép giá trị của `b` vào cuối danh sách kết quả và dịch `b` sang nút kế tiếp. Vòng lặp tự nhiên xử lý phần dư khi một danh sách kết thúc trước.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo một nút giả `dummy(0)` và con trỏ `tail = &dummy` để theo dõi nút cuối của danh sách mới.
2. **Bước 2:** Lặp trong khi `a != nullptr` hoặc `b != nullptr`:
   - Nếu `a != nullptr`: tạo nút mới mang giá trị `a->data`, nối vào `tail->next`, cập nhật `tail = tail->next` và dịch `a = a->next`.
   - Nếu `b != nullptr`: tạo nút mới mang giá trị `b->data`, nối vào `tail->next`, cập nhật `tail = tail->next` và dịch `b = b->next`.
3. **Bước 3:** Trả về `dummy.next` là con trỏ đầu của danh sách liên kết kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(m + n)$ với $m, n$ lần lượt là số nút của hai danh sách, vì mỗi nút ở cả hai danh sách được duyệt đúng một lần.
- **Độ phức tạp không gian:** $O(m + n)$ cho việc cấp phát các nút mới của danh sách kết quả (không gian phụ cho con trỏ là $O(1)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Hai danh sách độ dài bằng nhau | `List1 = [1, 2, 3]`, `List2 = [7, 13, 1]` | `[1, 7, 2, 13, 3, 1]` |
| 2 | Độ dài khác nhau, có số âm và trùng lặp | `List1 = [-5, 0]`, `List2 = [10, 10, 20, 30]` | `[-5, 10, 0, 10, 20, 30]` |
| 3 | Một danh sách rỗng | `List1 = []`, `List2 = [4, 5, 6]` | `[4, 5, 6]` |
| 4 | Cả hai danh sách rỗng | `List1 = []`, `List2 = []` | `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

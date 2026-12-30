# Bài 166: Detect Cycle in a linked list (Floyd’s Cycle Detection Algorithm) (Phát hiện chu trình trong danh sách liên kết bằng thuật toán Floyd)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_166_detect_cycle_in_a_linked_list_floyds_cycle_detection_al_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho con trỏ đầu `head` của một danh sách liên kết đơn. Hãy kiểm tra xem danh sách liên kết này có chứa chu trình (vòng lặp — tức có node mà con trỏ `next` trỏ ngược về một node trước đó) hay không, sử dụng không gian bộ nhớ phụ $O(1)$.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Đầu ra:** `true` nếu danh sách có chu trình (kèm hàm mở rộng tìm node bắt đầu chu trình), `false` nếu không có chu trình.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng (Thuật toán Thỏ và Rùa — Floyd's Tortoise and Hare):**
  - Sử dụng hai con trỏ `slow` (Rùa) và `fast` (Thỏ) cùng xuất phát từ `head`.
  - Ở mỗi bước, `slow` đi **1 bước** (`slow = slow->next`), còn `fast` đi **2 bước** (`fast = fast->next->next`).
  - Nếu danh sách **không có chu trình**, `fast` sẽ chạm tới `nullptr`.
  - Nếu danh sách **có chu trình**, cả hai sẽ đi vào vòng tròn; vì vận tốc tương đối của `fast` so với `slow` là $2 - 1 = 1$ bước mỗi lượt nên `fast` chắc chắn sẽ bắt kịp (`slow == fast`) trong tối đa 1 vòng lặp.
  - Để tìm điểm bắt đầu chu trình: khi `slow == fast`, đưa `slow` quay lại `head` rồi cho cả `slow` và `fast` cùng đi mỗi lần 1 bước; vị trí gặp nhau tiếp theo chính là node cửa chu trình.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `slow = head` và `fast = head`.
2. **Bước 2:** Lặp khi `fast != nullptr && fast->next != nullptr`:
   - Tiến `slow = slow->next`.
   - Tiến `fast = fast->next->next`.
   - Nếu `slow == fast`, kết luận có chu trình (`true`).
3. **Bước 3:** Nếu vòng lặp kết thúc mà không gặp nhau, kết luận không có chu trình (`false`).
4. **Bước 4 (Tìm node bắt đầu chu trình):** Khi `slow == fast`, gán `slow = head`; lặp khi `slow != fast` bằng cách tăng cả hai thêm 1 bước; khi gặp nhau trả về `slow`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số node trong danh sách. Nếu có chu trình, `fast` gặp `slow` sau không quá $n$ bước.
- **Độ phức tạp không gian:** $O(1)$ do chỉ dùng 2 con trỏ `slow` và `fast`, không cần hash set lưu các node đã thăm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Chu trình nối về giữa danh sách | `list = [1, 2, 3, 4, 5]`, `cyclePos = 2` | `hasCycle = true`, `startNode = 3` |
| 2 | Danh sách không có chu trình | `list = [1, 2, 3, 4, 5]`, `cyclePos = -1` | `hasCycle = false` |
| 3 | Chu trình nối về node đầu | `list = [10, 20, 30]`, `cyclePos = 0` | `hasCycle = true`, `startNode = 10` |
| 4 | Tự khuyên (1 node trỏ về chính nó) | `list = [99]`, `cyclePos = 0` | `hasCycle = true`, `startNode = 99` |
| 5 | Danh sách rỗng | `list = []`, `cyclePos = -1` | `hasCycle = false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

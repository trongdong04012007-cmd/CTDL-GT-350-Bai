# Bài 148: Remove duplicates from a sorted linked list (Loại bỏ phần tử trùng lặp trong danh sách liên kết đã sắp xếp)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_148_remove_duplicates_from_a_sorted_linked_list_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn đã được sắp xếp theo thứ tự tăng dần. Hãy xóa tất cả các node có giá trị trùng lặp sao cho mỗi giá trị chỉ xuất hiện đúng một lần.
- **Input:** Con trỏ đầu `head` của danh sách liên kết đơn đã sắp xếp.
- **Output:** Danh sách liên kết đơn chỉ còn các phần tử phân biệt theo đúng thứ tự ban đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Vì danh sách đã được sắp xếp nên các phần tử có giá trị bằng nhau luôn đứng **liền kề nhau**.
- Chỉ cần dùng một con trỏ `curr` duyệt từ đầu đến cuối danh sách, so sánh `curr->data` với `curr->next->data`. Nếu bằng nhau thì bỏ qua và giải phóng bộ nhớ node `curr->next`; nếu khác nhau thì tiến `curr` sang node tiếp theo.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo con trỏ duyệt `curr = head`.
2. **Bước 2:** Lặp khi `curr != nullptr && curr->next != nullptr`:
   - Nếu `curr->data == curr->next->data`:
     - Lưu `dup = curr->next`.
     - Nối vượt qua node trùng: `curr->next = dup->next`.
     - Giải phóng bộ nhớ `delete dup` (lúc này không tiến `curr` để tiếp tục kiểm tra các bản sao kế tiếp nếu có).
   - Ngược lại (`curr->data != curr->next->data`): tiến `curr = curr->next`.
3. **Bước 3:** Kết thúc vòng lặp, danh sách đã loại bỏ toàn bộ phần tử trùng lặp.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong danh sách (mỗi node chỉ được xét đúng một lần).
- **Độ phức tạp không gian:** $O(1)$ vì thao tác trực tiếp trên các node hiện có và chỉ dùng thêm con trỏ tạm.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Nhiều nhóm giá trị trùng nhau | `[1 -> 2 -> 2 -> 2 -> 3 -> 4 -> 4 -> 5]` | `[1 -> 2 -> 3 -> 4 -> 5]` |
| 2 | Danh sách rỗng và tất cả giống nhau | `[]` và `[7 -> 7 -> 7 -> 7]` | `[]` và `[7]` |
| 3 | Giá trị âm và số 0 trùng lặp | `[-10 -> -10 -> -3 -> 0 -> 0 -> 8]` | `[-10 -> -3 -> 0 -> 8]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

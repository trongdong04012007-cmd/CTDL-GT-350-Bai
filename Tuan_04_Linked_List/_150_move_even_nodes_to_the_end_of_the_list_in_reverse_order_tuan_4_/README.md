# Bài 150: Move even nodes to the end of the list in reverse order (Chuyển các node vị trí chẵn về cuối danh sách theo thứ tự đảo ngược)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_150_move_even_nodes_to_the_end_of_the_list_in_reverse_order_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn. Hãy tách các node nằm ở **vị trí chẵn** (tính theo chỉ số bắt đầu từ 1: vị trí 2, 4, 6, ...) ra khỏi danh sách ban đầu và chuyển chúng xuống cuối danh sách theo **thứ tự đảo ngược**, trong khi các node ở vị trí lẻ (1, 3, 5, ...) vẫn giữ nguyên thứ tự tương đối ở đầu danh sách.
- **Input:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Output:** Danh sách liên kết đơn đã được sắp xếp lại tại chỗ (in-place).

## 2. Ý tưởng & Cấu trúc dữ liệu
- Duyệt danh sách bằng con trỏ `odd` bắt đầu từ `head`.
- Với mỗi cặp node `(odd, odd->next)`, node `odd->next` chính là node ở vị trí chẵn. Ta gỡ `odd->next` ra khỏi chuỗi node lẻ và **chèn vào đầu** một danh sách phụ `even`.
- Việc chèn lần lượt từng node chẵn vào đầu danh sách `even` tự nhiên làm đảo ngược thứ tự các node chẵn mà không cần thêm bước đảo ngược riêng. Cuối cùng nối `even` vào sau node lẻ cuối cùng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `head == nullptr`, kết thúc hàm ngay.
2. **Bước 2:** Khởi tạo `odd = head` và danh sách tạm `even = nullptr`.
3. **Bước 3:** Lặp khi `odd != nullptr && odd->next != nullptr`:
   - Lưu `evenNode = odd->next`.
   - Ngắt `evenNode` khỏi chuỗi lẻ: `odd->next = evenNode->next`.
   - Chèn `evenNode` lên đầu danh sách `even`: `evenNode->next = even; even = evenNode;`.
   - Nếu `odd->next != nullptr`, cập nhật `odd = odd->next`; ngược lại `break` để `odd` giữ nguyên ở node lẻ cuối cùng.
4. **Bước 4:** Nối danh sách chẵn đã đảo ngược vào cuối chuỗi lẻ: `odd->next = even`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số node trong danh sách (chỉ duyệt một lượt duy nhất).
- **Độ phức tạp không gian:** $O(1)$ vì tái sử dụng các node có sẵn và chỉ dùng thêm một số lượng cố định biến con trỏ.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách độ dài lẻ (7 node) | `[1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7]` | `[1 -> 3 -> 5 -> 7 -> 6 -> 4 -> 2]` |
| 2 | Danh sách độ dài chẵn (6 node) | `[10 -> 25 -> 30 -> 45 -> 50 -> 65]` | `[10 -> 30 -> 50 -> 65 -> 45 -> 25]` |
| 3 | Trường hợp biên (rỗng, 1 và 2 node) | `[], [5], [5 -> 8]` | `[], [5], [5 -> 8]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

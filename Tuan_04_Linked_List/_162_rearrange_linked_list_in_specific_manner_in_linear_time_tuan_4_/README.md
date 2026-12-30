# Bài 162: Rearrange linked list in specific manner in linear time (Sắp xếp lại danh sách liên kết theo quy luật đặc biệt trong thời gian tuyến tính)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_162_rearrange_linked_list_in_specific_manner_in_linear_time_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một danh sách liên kết đơn gồm các node ở vị trí 1, 2, 3, ..., $n$. Hãy sắp xếp lại danh sách tại chỗ trong **thời gian tuyến tính $O(n)$** và **không gian phụ $O(1)$** sao cho:
- Tất cả các node ở vị trí **lẻ** (1, 3, 5, ...) giữ nguyên thứ tự ban đầu ở phần đầu danh sách.
- Tất cả các node ở vị trí **chẵn** (2, 4, 6, ...) được chuyển về phần cuối danh sách theo **thứ tự đảo ngược**.

Ví dụ: `1 -> 2 -> 3 -> 4 -> 5 -> 6` trở thành `1 -> 3 -> 5 -> 6 -> 4 -> 2`.

- **Đầu vào:** Con trỏ đầu `head` của danh sách liên kết đơn.
- **Đầu ra:** Con trỏ đầu `head` sau khi sắp xếp lại.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node` gồm `data` và `next`).
- **Ý tưởng:**
  - Duyệt danh sách bằng con trỏ `odd` bắt đầu từ `head` (luôn đứng tại node vị trí lẻ).
  - Với mỗi node lẻ `odd`, node kế tiếp `odd->next` chính là một node vị trí chẵn. Ta tách node chẵn này ra và nối `odd->next` sang node lẻ tiếp theo (`evenNode->next`).
  - Thay vì giữ thứ tự xuôi cho các node chẵn rồi đảo ngược ở lượt thứ hai, ta **chèn trực tiếp** từng node chẵn tách được vào đầu một danh sách phụ `even`. Nhờ thao tác chèn đầu, danh sách `even` tự động có thứ tự đảo ngược sau một lượt duyệt duy nhất.
  - Cuối cùng nối `even` vào sau node lẻ cuối cùng.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu danh sách rỗng hoặc chỉ có 1 node (`head == nullptr || head->next == nullptr`), trả về `head`.
2. **Bước 2:** Khởi tạo `odd = head` và `even = nullptr`.
3. **Bước 3:** Lặp khi `odd != nullptr && odd->next != nullptr`:
   - Lưu `evenNode = odd->next`.
   - Bỏ qua node chẵn: `odd->next = evenNode->next`.
   - Chèn `evenNode` vào đầu `even`: `evenNode->next = even; even = evenNode`.
   - Nếu `odd->next == nullptr` thì dừng vòng lặp để giữ `odd` trỏ đúng vào node lẻ cuối cùng; ngược lại tiến `odd = odd->next`.
4. **Bước 4:** Nối danh sách chẵn đã đảo ngược vào cuối danh sách lẻ: `odd->next = even`.
5. **Bước 5:** Trả về `head`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số node, vì toàn bộ thuật toán chỉ duyệt qua danh sách đúng **1 lượt**.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ thao tác trực tiếp trên con trỏ của các node hiện có.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Danh sách có số lượng phần tử chẵn | `[1, 2, 3, 4, 5, 6]` | `[1, 3, 5, 6, 4, 2]` |
| 2 | Danh sách có số lượng phần tử lẻ | `[1, 2, 3, 4, 5, 6, 7]` | `[1, 3, 5, 7, 6, 4, 2]` |
| 3 | Danh sách rỗng | `[]` | `[]` |
| 4 | Danh sách 1 phần tử | `[42]` | `[42]` |
| 5 | Danh sách 2 phần tử | `[10, 20]` | `[10, 20]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

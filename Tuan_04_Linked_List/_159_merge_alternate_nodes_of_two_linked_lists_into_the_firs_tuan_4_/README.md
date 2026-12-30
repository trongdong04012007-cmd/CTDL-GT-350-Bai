# Bài 159: Merge alternate nodes of two linked lists into the first list (Ghép xen kẽ các nút của hai danh sách liên kết vào danh sách đầu tiên)

- **Tuần:** Tuần 4 — Linked List
- **Thư mục:** `_159_merge_alternate_nodes_of_two_linked_lists_into_the_firs_tuan_4_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho hai danh sách liên kết đơn `a` và `b`. Hãy chèn các nút của danh sách `b` vào các vị trí xen kẽ trong danh sách `a` trực tiếp tại chỗ (`in-place`). Chỉ chèn cho đến khi hết các vị trí xen kẽ của `a`; các nút còn dư của `b` (nếu `b` dài hơn `a`) phải được giữ nguyên trong danh sách `b` (tức con trỏ `b` được cập nhật trỏ tới phần dư đó, hoặc `nullptr` nếu `b` không còn nút dư).

- **Đầu vào (Input):** Con trỏ đầu `a` và tham chiếu con trỏ đầu `b` của hai danh sách liên kết đơn.
- **Đầu ra (Output):** Danh sách `a` sau khi được chèn xen kẽ các nút từ `b`, và con trỏ `b` trỏ đến phần nút dư còn lại (hoặc `nullptr`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Danh sách liên kết đơn (`Node`).
- **Ý tưởng:** Duyệt đồng thời hai danh sách bằng `aCurr` và `bCurr`. Tại mỗi bước còn cả `aCurr` và `bCurr`, ta lưu lại các nút kế tiếp `aNext = aCurr->next` và `bNext = bCurr->next`, sau đó thực hiện chèn trực tiếp nút `bCurr` vào ngay giữa `aCurr` và `aNext`. Khi vòng lặp kết thúc, `bCurr` chính là đầu của phần dư còn lại của danh sách `b`, nên ta cập nhật `b = bCurr`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `aCurr = a` và `bCurr = b`.
2. **Bước 2:** Lặp trong khi `aCurr != nullptr && bCurr != nullptr`:
   - Lưu lại `aNext = aCurr->next` và `bNext = bCurr->next`.
   - Chèn `bCurr` sau `aCurr`: gán `bCurr->next = aNext` và `aCurr->next = bCurr`.
   - Dịch sang cặp tiếp theo: `aCurr = aNext`, `bCurr = bNext`.
3. **Bước 3:** Cập nhật `b = bCurr` để con trỏ `b` trỏ tới phần nút dư (hoặc `nullptr` nếu đã dùng hết `b`).

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(\min(m, n))$ với $m, n$ là số nút của hai danh sách `a` và `b`, vì vòng lặp dừng ngay khi danh sách ngắn hơn kết thúc.
- **Độ phức tạp không gian:** $O(1)$ vì chỉ thao tác thay đổi liên kết con trỏ tại chỗ, không cấp phát nút mới.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | B dài hơn A | `A = [1, 2, 3], B = [4, 5, 6, 7, 8]` | `A = [1, 4, 2, 5, 3, 6], B = [7, 8]` |
| 2 | A dài hơn B, có số âm & trùng lặp | `A = [-1, 0, 10, 10], B = [5, 6]` | `A = [-1, 5, 0, 6, 10, 10], B = []` |
| 3 | Danh sách A rỗng | `A = [], B = [7, 8, 9]` | `A = [], B = [7, 8, 9]` |
| 4 | Danh sách B rỗng | `A = [1, 2], B = []` | `A = [1, 2], B = []` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

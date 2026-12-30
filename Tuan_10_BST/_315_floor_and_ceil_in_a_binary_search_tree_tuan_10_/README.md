# Bài 315: Floor and Ceil in a Binary Search Tree (Tìm giá trị Floor và Ceil trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_315_floor_and_ceil_in_a_binary_search_tree_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) và một giá trị khóa `key`. Hãy tìm:
- **Floor(`key`):** Giá trị lớn nhất trong BST nhỏ hơn hoặc bằng `key`.
- **Ceil(`key`):** Giá trị nhỏ nhất trong BST lớn hơn hoặc bằng `key`.

Nếu Floor hoặc Ceil không tồn tại (chẳng hạn `key` nhỏ hơn mọi phần tử hoặc lớn hơn mọi phần tử trong cây), đánh dấu không tồn tại (`NONE`).

- **Input:** Con trỏ gốc `root` của BST và số nguyên `key`.
- **Output:** Cặp `(Floor, Ceil)`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta có thể tìm đồng thời cả `Floor` và `Ceil` chỉ trong **một lần duyệt duy nhất** từ gốc xuống lá:
- Nếu `curr->data == key`, cả `Floor` và `Ceil` đều chính là `key`, dừng ngay.
- Nếu `key < curr->data`, nút `curr` lớn hơn `key` nên là một ứng cử viên cho `Ceil` (ta cập nhật `ceil = curr->data` vì càng đi sâu, các nút lớn hơn `key` trên đường đi càng sát `key` hơn), sau đó rẽ sang trái.
- Nếu `key > curr->data`, nút `curr` nhỏ hơn `key` nên là một ứng cử viên cho `Floor` (cập nhật `floor = curr->data`), sau đó rẽ sang phải.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo `hasFloor = false`, `hasCeil = false`, `curr = root`.
2. **Bước 2:** Lặp khi `curr != nullptr`:
   - Nếu `curr->data == key`: gán cả `floorVal = ceilVal = key` (cùng cờ `true`) và trả về kết quả.
   - Nếu `key < curr->data`: cập nhật `hasCeil = true; ceilVal = curr->data; curr = curr->left;`.
   - Nếu `key > curr->data`: cập nhật `hasFloor = true; floorVal = curr->data; curr = curr->right;`.
3. **Bước 3:** Trả về cấu trúc `FloorCeil` chứa kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(h)$ với $h$ là chiều cao của BST ($O(\log n)$ nếu cây cân bằng, $O(n)$ nếu cây bị lệch).
- **Độ phức tạp không gian:** $O(1)$ vì sử dụng vòng lặp không đệ quy.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST 7 nút với khóa giữa, trùng khớp, ngoài khoảng | BST `[8, 4, 12, 2, 6, 10, 14]`, `key = 5, 8, 1, 15` | `(4, 6)`, `(8, 8)`, `(NONE, 2)`, `(14, NONE)` |
| 2 | Cây rỗng và cây 1 nút | Cây rỗng `key = 10`; BST `[10]` với `key = 5, 10, 15` | `(NONE, NONE)`, `(NONE, 10)`, `(10, 10)`, `(10, NONE)` |
| 3 | BST chứa các khóa âm | BST `[-10, -20, -5, -15, 0]`, `key = -12, -3` | `(-15, -10)`, `(-5, 0)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

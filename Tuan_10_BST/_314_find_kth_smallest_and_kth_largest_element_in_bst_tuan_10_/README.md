# Bài 314: Find K’th smallest and K’th largest element in BST (Tìm phần tử nhỏ thứ K và lớn thứ K trong BST)

- **Tuần:** Tuần 10 — BST
- **Thư mục:** `_314_find_kth_smallest_and_kth_largest_element_in_bst_tuan_10_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây tìm kiếm nhị phân (BST) gồm các khóa phân biệt và một số nguyên dương `k`. Hãy tìm **phần tử nhỏ thứ `k`** và **phần tử lớn thứ `k`** trong BST. Nếu cây rỗng hoặc `k` nằm ngoài khoảng `[1, N]` (với `N` là số nút), báo kết quả không hợp lệ.

- **Input:** Con trỏ gốc `root` của BST và số nguyên `k`.
- **Output:** Cặp giá trị `(kthSmallest, kthLargest)` hoặc trạng thái không hợp lệ (`false`).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Duyệt Inorder (Left - Node - Right)** trên BST luôn cho dãy giá trị **tăng dần** → phần tử thứ `k` thăm được chính là phần tử nhỏ thứ `k`.
- **Duyệt Reverse Inorder (Right - Node - Left)** trên BST luôn cho dãy giá trị **giảm dần** → phần tử thứ `k` thăm được chính là phần tử lớn thứ `k`.

Ta cài đặt bằng **vòng lặp kết hợp `std::stack<Node*>`** để dừng ngay lập tức khi đếm đủ `k` nút, không cần duyệt toàn bộ cây nếu `k` nhỏ.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra `root == nullptr || k <= 0`, nếu đúng trả về `false`.
2. **Bước 2 (Tìm nhỏ thứ `k`):** Khởi tạo `std::stack<Node*>`, `curr = root`, `count = 0`. Đẩy toàn bộ nhánh trái xuống ngăn xếp, bật nút đỉnh `curr`, tăng `count`. Nếu `count == k` thì lưu kết quả và trả về `true`; ngược lại chuyển sang `curr->right`.
3. **Bước 3 (Tìm lớn thứ `k`):** Tương tự Bước 2 nhưng đổi hướng: ưu tiên đẩy toàn bộ nhánh phải xuống ngăn xếp, bật nút đỉnh, tăng `count`, rồi chuyển sang `curr->left`.
4. **Bước 4:** Nếu ngăn xếp rỗng mà chưa đạt `k`, trả về `false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(h + k)$ với $h$ là chiều cao cây BST (chỉ đi xuống đường dẫn cao tối đa $h$ rồi thăm đúng $k$ nút).
- **Độ phức tạp không gian:** $O(h)$ cho kích thước tối đa của ngăn xếp `std::stack`.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | BST 7 nút với `k = 2, 1, 7` | BST `[15, 10, 20, 8, 12, 16, 25]`, `k = 2, 1, 7` | `(10, 20)`, `(8, 25)`, `(25, 8)` |
| 2 | Cây rỗng, 1 nút, `k` ngoài biên | Cây rỗng `k=1`; BST `[42]` với `k=1, 2, 0` | `INVALID`, `(42, 42)`, `INVALID`, `INVALID` |
| 3 | BST chứa số âm | BST `[-5, -10, -3, -20, 0]`, `k = 3, 2` | `(-5, -5)`, `(-10, -3)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

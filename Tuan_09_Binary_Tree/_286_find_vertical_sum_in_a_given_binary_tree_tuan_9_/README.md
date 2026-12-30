# Bài 286: Find Vertical Sum in a given Binary Tree (Tính tổng theo cột dọc trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_286_find_vertical_sum_in_a_given_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy tính **tổng các nút nằm trên cùng một đường thẳng đứng (cột dọc)** khi chiếu cây xuống trục hoành, theo thứ tự từ trái sang phải.

Quy ước khoảng cách ngang (*horizontal distance — `hd`*):
- Nút gốc có `hd = 0`.
- Con trái của một nút có `hd - 1`.
- Con phải của một nút có `hd + 1`.

- **Input:** Con trỏ nút gốc `root` của cây nhị phân.
- **Output:** Danh sách các cặp `(hd, sum)` biểu diễn tổng giá trị của từng cột dọc theo thứ tự `hd` tăng dần (từ trái sang phải).

## 2. Ý tưởng & Cấu trúc dữ liệu
Các nút nằm trên cùng một cột dọc sẽ có **cùng giá trị khoảng cách ngang `hd`**.
- Ta dùng một `std::map<int, long long> colSums` ánh xạ từ `hd` sang tổng giá trị các nút tại cột đó (`long long` giúp tránh tràn số khi cộng nhiều giá trị lớn).
- Vì `std::map` tự động sắp xếp khóa `hd` theo thứ tự tăng dần, khi duyệt hết map ta sẽ thu được đúng thứ tự các cột dọc từ trái sang phải.
- Chỉ cần một lần duyệt DFS bất kỳ (ví dụ Pre-order) truyền kèm tham số `hd` để cộng dồn `colSums[hd] += root->data`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Khởi tạo `std::map<int, long long> colSums` rỗng.
- **Bước 2:** Gọi hàm đệ quy `verticalSumHelper(root, 0, colSums)` bắt đầu từ nút gốc với `hd = 0`.
- **Bước 3:** Tại mỗi nút `root != nullptr`:
  - Cộng `root->data` vào `colSums[hd]`.
  - Gọi đệ quy cho `root->left` với khoảng cách ngang `hd - 1`.
  - Gọi đệ quy cho `root->right` với khoảng cách ngang `hd + 1`.
- **Bước 4:** Chuyển toàn bộ các cặp `(hd, sum)` từ `colSums` vào `std::vector<std::pair<int, long long>>` theo thứ tự từ trái sang phải và trả về kết quả.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \log w)$ với $n$ là số nút của cây và $w$ là số cột dọc (chiều rộng ngang của cây), do mỗi nút thực hiện một thao tác cập nhật trên `std::map` có kích thước tối đa $w$.
- **Độ phức tạp không gian:** $O(w + h)$ với $w$ là số phần tử lưu trong `std::map` và $h$ là chiều cao cây cho ngăn xếp đệ quy (trường hợp xấu nhất $O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cơ bản: cây nhị phân đầy đủ 7 nút | Cây `[1, 2, 3, 4, 5, 6, 7]` | `(-2: 4), (-1: 2), (0: 12), (1: 3), (2: 7)` |
| 2 | Biên: cây rỗng và cây 1 nút | Cây rỗng `nullptr`; Cây 1 nút `[99]` | `[]` và `[(0: 99)]` |
| 3 | Đặc biệt: giá trị âm triệt tiêu về 0 | Cây `[10, -4, 8, -6, -4, -1]` | `(-1: -5), (0: 0), (1: 8)` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

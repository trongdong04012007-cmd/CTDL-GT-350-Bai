# Bài 297: Find maximum width of given binary tree (Tìm chiều rộng lớn nhất của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_297_find_maximum_width_of_given_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy tìm **chiều rộng lớn nhất** (maximum width) của cây. Chiều rộng của một mức là số lượng nút thực tế có mặt ở mức đó; chiều rộng lớn nhất là giá trị lớn nhất trên tất cả các mức của cây (với cây rỗng, chiều rộng bằng `0`).

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.  
**Đầu ra (Output):** Số nguyên là chiều rộng lớn nhất của cây.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Hàng đợi (`std::queue<const Node*>`) dùng cho duyệt theo từng mức (Level-order BFS).
- **Ý tưởng giải thuật:**
  - Duyệt cây từng mức một bằng BFS. Trước khi xử lý một mức mới, kích thước hàng đợi `q.size()` chính xác là số lượng nút thuộc mức đó.
  - Cập nhật `best = max(best, levelWidth)` qua mọi mức để tìm được chiều rộng lớn nhất.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `0`.
2. **Bước 2:** Khởi tạo hàng đợi `q`, đẩy `root` vào `q`, và đặt `best = 0`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy `levelWidth = q.size()`.
   - Cập nhật `best = max(best, levelWidth)`.
   - Lặp `levelWidth` lần: lấy nút `curr` ra khỏi `q`, đẩy `curr->left` và `curr->right` (nếu khác `nullptr`) vào `q`.
4. **Bước 4:** Trả về `best`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số nút trong cây, vì mỗi nút được đưa vào và lấy ra khỏi hàng đợi đúng một lần.
- **Độ phức tạp không gian:** $\mathcal{O}(w)$ với $w$ là chiều rộng lớn nhất của cây (tối đa $\mathcal{O}(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây không đối xứng, rộng nhất ở mức 2 | Cây có số nút theo mức `[1, 2, 3, 1]` | `3` |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[99]` | `0` và `1` |
| 3 | Cây nhị phân đầy đủ 3 mức và cây lệch zig-zag | Cây 7 nút đầy đủ và cây lệch 4 nút | `4` và `1` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

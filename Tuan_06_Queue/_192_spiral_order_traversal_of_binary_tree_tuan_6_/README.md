# Bài 192: Spiral Order Traversal of Binary Tree (Duyệt cây nhị phân theo thứ tự xoắn ốc)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_192_spiral_order_traversal_of_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Hãy duyệt tất cả các nút của cây theo **thứ tự xoắn ốc (Spiral / Zigzag Order)**:
- Tầng gốc (tầng 0) duyệt từ **trái sang phải**.
- Tầng 1 duyệt từ **phải sang trái**.
- Tầng 2 duyệt từ **trái sang phải**, và cứ thế luân phiên đổi chiều giữa các tầng liên tiếp.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa giá trị các nút theo đúng thứ tự xoắn ốc.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng cấu trúc dữ liệu **hàng đợi (`std::queue<Node*>`)** để duyệt cây theo từng tầng (BFS - Level Order Traversal), kết hợp với một biến cờ `bool leftToRight` để xác định hướng ghi kết quả của tầng hiện tại:
- Với mỗi tầng có kích thước `sz`, ta cấp phát mảng tạm `level` có độ dài `sz`.
- Khi lấy nút thứ `i` ra khỏi hàng đợi (luôn theo thứ tự trái sang phải), nếu `leftToRight == true` thì lưu vào `level[i]`; ngược lại lưu vào `level[sz - 1 - i]`.
- Cách này giúp ta chỉ cần đẩy con trái rồi con phải vào hàng đợi như BFS thông thường, tránh phải đảo ngược toàn bộ hàng đợi hay dùng hai stack phức tạp.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`, đặt `leftToRight = true`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy số lượng nút ở tầng hiện tại: `sz = q.size()`.
   - Tạo mảng `level` kích thước `sz`.
   - Lặp `i` từ `0` đến `sz - 1`:
     - Lấy nút `curr` ở đầu hàng đợi và xóa khỏi `q`.
     - Tính chỉ số đích: `idx = leftToRight ? i : (sz - 1 - i)` và gán `level[idx] = curr->val`.
     - Nếu `curr->left != nullptr`, đưa `curr->left` vào `q`.
     - Nếu `curr->right != nullptr`, đưa `curr->right` vào `q`.
   - Nối toàn bộ phần tử của `level` vào mảng kết quả `result`.
   - Đảo trạng thái `leftToRight = !leftToRight` cho tầng kế tiếp.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Mỗi nút được đưa vào và lấy ra khỏi hàng đợi đúng 1 lần.
- **Độ phức tạp không gian:** $O(n)$. Trong trường hợp cây đầy đủ, hàng đợi và mảng tạm `level` chứa tối đa $O(n)$ phần tử ở tầng cuối cùng.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 3 tầng | `[1, 2, 3, 4, 5, 6, 7]` | `[1, 3, 2, 4, 5, 6, 7]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây chỉ có 1 nút | `[42]` | `[42]` |
| 3 | Cây không cân bằng, có số âm và giá trị trùng | `[-10, 5, 5, -3, null, null, 8, 12]` | `[-10, 5, 5, -3, 8, 12]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

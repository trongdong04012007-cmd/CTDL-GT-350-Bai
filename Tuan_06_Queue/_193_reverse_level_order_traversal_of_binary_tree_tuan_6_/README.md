# Bài 193: Reverse Level Order Traversal of Binary Tree (Duyệt cây nhị phân theo tầng từ dưới lên)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_193_reverse_level_order_traversal_of_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Hãy in ra các nút của cây theo **thứ tự từng tầng ngược (Reverse Level Order)**: các tầng ở sâu nhất (dưới cùng) được duyệt trước cho đến tầng gốc (trên cùng). Trong cùng một tầng, các nút vẫn được liệt kê từ **trái sang phải**.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa các nút theo thứ tự từ tầng cuối lên tầng gốc, trái sang phải trên từng tầng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta kết hợp **hàng đợi (`std::queue<Node*>`)** và **ngăn xếp (`std::stack<int>`)**:
- Nếu duyệt BFS thông thường (đẩy con trái rồi con phải) và đưa vào ngăn xếp, khi lấy ra từ ngăn xếp thì tầng bị đảo ngược từ dưới lên trên nhưng thứ tự trong cùng một tầng lại bị đảo thành phải sang trái.
- Để giữ đúng thứ tự **trái sang phải** trong mỗi tầng sau khi pop khỏi ngăn xếp, trong quá trình BFS ta **đẩy con phải vào hàng đợi trước, rồi mới đẩy con trái**.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q` và `std::stack<int> st`. Đẩy `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy nút `curr` ở đầu hàng đợi và xóa khỏi `q`.
   - Đẩy `curr->val` vào ngăn xếp `st`.
   - Nếu `curr->right != nullptr`, đẩy `curr->right` vào `q`.
   - Nếu `curr->left != nullptr`, đẩy `curr->left` vào `q`.
4. **Bước 4:** Lần lượt pop từng phần tử từ `st` và thêm vào mảng kết quả `result`.
5. **Bước 5:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Mỗi nút vào/ra khỏi `queue` 1 lần và vào/ra khỏi `stack` 1 lần.
- **Độ phức tạp không gian:** $O(n)$ cho cả `queue` và `stack` để lưu trữ các nút của cây.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 3 tầng | `[1, 2, 3, 4, 5, 6, 7]` | `[4, 5, 6, 7, 2, 3, 1]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây chỉ có 1 nút | `[99]` | `[99]` |
| 3 | Cây lệch không đều có số âm và 0 | `[10, -2, 7, null, 0, -5]` | `[-5, 0, -2, 7, 10]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

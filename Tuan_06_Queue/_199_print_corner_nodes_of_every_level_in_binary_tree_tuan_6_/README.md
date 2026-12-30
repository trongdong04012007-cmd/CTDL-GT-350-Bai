# Bài 199: Print corner nodes of every level in binary tree (In các nút góc ở mỗi tầng của cây nhị phân)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_199_print_corner_nodes_of_every_level_in_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Ở mỗi tầng từ trên xuống dưới, hãy in ra **các nút ở hai đầu góc (corner nodes)**: tức là nút trái nhất và nút phải nhất của tầng đó. Nếu một tầng chỉ có duy nhất một nút (ví dụ nút gốc hoặc nhánh bị lệch), nút đó chỉ được in một lần.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa các nút góc của từng tầng theo thứ tự từ trên xuống, trái sang phải.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta dùng **hàng đợi (`std::queue<Node*>`)** để duyệt cây theo từng tầng (BFS).
- Ở mỗi tầng có `sz` nút, chỉ số nút chạy từ `0` đến `sz - 1`.
- Nút trái nhất có chỉ số `i == 0` và nút phải nhất có chỉ số `i == sz - 1`.
- Khi dùng điều kiện gộp `if (i == 0 || i == sz - 1)`, trường hợp tầng có 1 nút (`sz == 1`, `i == 0`) sẽ tự động chỉ thêm nút đó **đúng 1 lần**, không bị trùng lặp.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy số lượng nút ở tầng hiện tại: `sz = q.size()`.
   - Lặp `i` từ `0` đến `sz - 1`:
     - Lấy nút `curr = q.front()`, xóa khỏi `q`.
     - Nếu `i == 0 || i == sz - 1`, thêm `curr->val` vào mảng kết quả `result`.
     - Nếu `curr->left != nullptr`, đưa `curr->left` vào `q`.
     - Nếu `curr->right != nullptr`, đưa `curr->right` vào `q`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây (mỗi nút qua hàng đợi đúng 1 lần).
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi (tối đa bằng độ rộng lớn nhất của cây).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân đầy đủ 3 tầng | `[1, 2, 3, 4, 5, 6, 7]` | `[1, 2, 3, 4, 7]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây 1 nút | `[88]` | `[88]` |
| 3 | Cây có tầng cuối chỉ có 1 nút giá trị âm | `[15, 10, 20, 8, 12, 16, 25, -3]` | `[15, 10, 20, 8, 25, -3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

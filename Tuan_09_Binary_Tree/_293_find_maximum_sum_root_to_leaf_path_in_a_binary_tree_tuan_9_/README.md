# Bài 293: Find maximum sum root-to-leaf path in a binary tree (Tìm đường đi từ gốc đến lá có tổng lớn nhất trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_293_find_maximum_sum_root_to_leaf_path_in_a_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có giá trị các nút là số nguyên (có thể âm hoặc dương). Hãy tìm tổng lớn nhất của một đường đi bắt đầu từ nút gốc (`root`) và kết thúc tại một nút lá (`leaf`), đồng thời in ra dãy các nút trên đường đi đó.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Giá trị tổng lớn nhất `maxSum` và danh sách các nút `path` từ gốc đến lá đạt tổng lớn nhất (trả về `false` nếu cây rỗng).

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng quy hoạch động trên cây (duyệt hậu tự Bottom-up):
- Với mỗi nút `root`, giá trị đường đi tốt nhất từ `root` xuống lá là `root->data + max(bestLeft, bestRight)` (chỉ xét các nhánh con thực sự tồn tại để đảm bảo đường đi bắt buộc kết thúc ở nút lá, đặc biệt quan trọng khi cây có nút mang giá trị âm).
- Dùng **`std::unordered_map<const Node*, Node*>`** (`nextChild`) để ghi nhận con tối ưu được chọn tại mỗi nút, giúp truy vết đường đi từ gốc xuống lá trong thời gian tuyến tính mà không cần sao chép mảng nhiều lần.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, gán `maxSum = 0`, `path` rỗng và trả về `false`.
2. **Bước 2:** Gọi hàm đệ quy `computeMaxDown(root, nextChild)`:
   - Nếu `root` là nút lá, lưu `nextChild[root] = nullptr` và trả về `root->data`.
   - Nếu `root` có 1 hoặc 2 con, tính tổng tối đa của các con hiện có, chọn nhánh lớn hơn để lưu vào `nextChild[root]` và trả về `root->data + bestSub`.
3. **Bước 3:** Gán kết quả trả về cho `maxSum`.
4. **Bước 4:** Bắt đầu từ `curr = root`, lần lượt đẩy `curr->data` vào `path` và di chuyển `curr = nextChild[curr]` cho tới `nullptr`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ trung bình với $N$ là số nút của cây, vì mỗi nút được tính toán một lần và quá trình truy vết mất tối đa $O(H) \le O(N)$.
- **Độ phức tạp không gian:** $O(N)$ để lưu bảng truy vết `nextChild` và ngăn xếp đệ quy $O(H)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây cơ bản nhiều nhánh | `[1, 2, 3, 8, 4, 5, 6, ..., 10, 7, 9, 5]` | `sum = 18`, `path = [1, 3, 5, 9]` |
| 2 | Cây rỗng và cây 1 nút âm | `[]` và `[-7]` | `found = false` và `sum = -7, path = [-7]` |
| 3 | Cây chứa các số âm (buộc đi tới lá) | `[5, -10, -2, null, null, -3, -1]` | `sum = 2`, `path = [5, -2, -1]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

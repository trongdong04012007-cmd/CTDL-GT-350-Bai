# Bài 288: Find the diagonal sum of given binary tree (Tính tổng theo đường chéo của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_288_find_the_diagonal_sum_of_given_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có giá trị các nút là số nguyên. Hãy tính tổng các nút nằm trên từng đường chéo có độ dốc $-45^\circ$ (hướng xuống bên phải), theo thứ tự từ đường chéo trên cùng (chứa nút gốc) xuống các đường chéo bên dưới.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<long long>` chứa tổng giá trị các nút trên mỗi đường chéo theo thứ tự chỉ số `0, 1, 2, ...`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Gán cho mỗi nút một chỉ số đường chéo `diag`:
- Nút gốc có `diag = 0`.
- Khi đi sang **con phải**, nút nằm trên **cùng đường chéo**, nên chỉ số giữ nguyên là `diag`.
- Khi đi sang **con trái**, nút chuyển xuống **đường chéo kế tiếp**, nên chỉ số tăng lên `diag + 1`.

Cấu trúc dữ liệu sử dụng:
- **`std::vector<long long>`:** Lưu trực tiếp tổng của từng đường chéo tại chỉ số `diag` tương ứng, giúp truy cập $O(1)$ thay vì dùng `std::map`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo mảng `sums` rỗng.
2. **Bước 2:** Gọi hàm đệ quy DFS `diagonalSumHelper(root, 0, sums)`.
3. **Bước 3:** Tại mỗi nút `root != nullptr`, nếu `diag >= sums.size()`, mở rộng kích thước `sums` lên `diag + 1` với giá trị khởi tạo `0`.
4. **Bước 4:** Cộng `root->data` vào `sums[diag]`.
5. **Bước 5:** Gọi đệ quy cho `root->left` với `diag + 1` và `root->right` với `diag`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số lượng nút của cây, vì mỗi nút chỉ được duyệt qua đúng một lần và thao tác cộng vào `std::vector` tốn $O(1)$.
- **Độ phức tạp không gian:** $O(H + D)$ với $H$ là chiều cao cây (cho ngăn xếp đệ quy) và $D$ là số lượng đường chéo ($D \le N$); trường hợp xấu nhất là $O(N)$.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân chuẩn gồm 3 đường chéo | `[1, 2, 3, 4, null, 5, 6, null, null, 7, 8]` | `[10, 15, 11]` |
| 2 | Cây rỗng và cây 1 nút | `[]` và `[25]` | `[]` và `[25]` |
| 3 | Cây có số âm và lệch không đều | `[10, -5, -2, -3, 4, null, 7]` | `[15, -1, -3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

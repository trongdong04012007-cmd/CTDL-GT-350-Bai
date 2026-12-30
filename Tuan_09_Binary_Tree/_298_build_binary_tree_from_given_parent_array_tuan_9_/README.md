# Bài 298: Build Binary Tree from given Parent array (Dựng cây nhị phân từ mảng cha)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_298_build_binary_tree_from_given_parent_array_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng số nguyên `parent` gồm $n$ phần tử, trong đó `parent[i]` cho biết chỉ số của nút cha đối với nút có giá trị `i` ($0 \le i < n$). Riêng nút gốc có giá trị `parent[i] == -1`. Hãy xây dựng lại cây nhị phân tương ứng và trả về con trỏ tới nút gốc.

**Đầu vào (Input):** Mảng số nguyên `parent` kích thước $n$.  
**Đầu ra (Output):** Con trỏ gốc `root` của cây nhị phân đã dựng.

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Mảng phụ `std::vector<Node*> nodes(n)` để ánh xạ trực tiếp từ chỉ số `i` sang địa chỉ của nút `i` trong thời gian $\mathcal{O}(1)$.
- **Ý tưởng giải thuật:**
  - Nếu tạo sẵn toàn bộ $n$ nút trước, thì khi duyệt `parent[i]` ở bất kỳ thứ tự nào (kể cả nút con xuất hiện trước nút cha), ta đều có thể gắn ngay `nodes[i]` làm con của `nodes[parent[i]]` mà không cần duyệt nhiều lần hay tìm kiếm lại cha.
  - Con đầu tiên gặp được gắn vào `p->left`, con thứ hai gắn vào `p->right`.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `parent` rỗng, trả về `nullptr`.
2. **Bước 2:** Khởi tạo mảng `nodes` kích thước $n$, cấp phát `nodes[i] = new Node(i)` cho mọi $0 \le i < n$.
3. **Bước 3:** Đặt `root = nullptr`, duyệt `i` từ `0` đến $n - 1$:
   - Nếu `parent[i] == -1`, gán `root = nodes[i]`.
   - Ngược lại, đặt `p = nodes[parent[i]]`: nếu `p->left == nullptr` thì gán `p->left = nodes[i]`, ngược lại gán `p->right = nodes[i]`.
4. **Bước 4:** Trả về `root`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n)$ với $n$ là số phần tử của mảng `parent` (một vòng lặp khởi tạo nút và một vòng lặp gắn con trỏ).
- **Độ phức tạp không gian:** $\mathcal{O}(n)$ để lưu mảng `nodes` gồm $n$ con trỏ nút (ngoài bộ nhớ của chính $n$ nút trong cây).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây tổng quát 7 nút | `parent = [-1, 0, 0, 1, 1, 3, 5]` | Inorder `[6, 5, 3, 1, 4, 0, 2]`, Preorder `[0, 1, 3, 5, 6, 4, 2]` |
| 2 | Mảng rỗng và mảng 1 nút | `[]` và `[-1]` | `nullptr` và cây gốc `0` |
| 3 | Nút gốc không nằm ở đầu mảng | `parent = [1, 2, 3, -1]` | Preorder `[3, 2, 1, 0]`, toàn bộ liên kết cha-con hợp lệ |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

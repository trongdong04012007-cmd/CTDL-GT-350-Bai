# Bài 284: Print all paths from root to leaf nodes in given binary tree (In tất cả đường đi từ gốc đến lá trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_284_print_all_paths_from_root_to_leaf_nodes_in_given_binary_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy tìm và in ra tất cả các đường đi từ nút gốc (`root`) đến mọi nút lá (`leaf node`, là nút không có cả con trái lẫn con phải).

- **Input:** Con trỏ nút gốc `root` của cây nhị phân.
- **Output:** Danh sách tất cả các đường đi từ gốc đến lá theo thứ tự từ trái sang phải (mỗi đường đi là một danh sách giá trị các nút đi qua).

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta dùng kỹ thuật **Duyệt theo chiều sâu (DFS) kết hợp Quay lui (Backtracking)**:
- Duy trì một `std::vector<int> currentPath` lưu chuỗi các nút trên đường đi hiện tại từ gốc xuống nút đang xét.
- Khi đi xuống một nút, ta thêm giá trị nút đó vào `currentPath`.
- Nếu nút đó là **nút lá** (`left == nullptr && right == nullptr`), ta lưu lại bản sao của `currentPath` vào danh sách kết quả `allPaths`.
- Nếu không phải lá, ta lần lượt đệ quy sang con trái rồi con phải.
- Trước khi quay lui lên nút cha, ta gọi `currentPath.pop_back()` để xóa nút hiện tại khỏi đường đi.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Khởi tạo `allPaths` rỗng và `currentPath` rỗng, gọi `collectPathsHelper(root, currentPath, allPaths)`.
- **Bước 2:** Nếu `root == nullptr`, kết thúc lời gọi hiện tại.
- **Bước 3:** Thêm `root->data` vào cuối `currentPath`.
- **Bước 4:** Kiểm tra nếu `root->left == nullptr && root->right == nullptr`: thêm `currentPath` vào `allPaths`. Ngược lại, gọi đệ quy cho `root->left` và `root->right`.
- **Bước 5:** Gọi `currentPath.pop_back()` để khôi phục trạng thái trước khi quay lui.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n \cdot h)$ trong trường hợp xấu nhất (hoặc chặt hơn là $O(n + \text{tổng độ dài các đường đi})$), với $n$ là số nút và $h$ là chiều cao cây (do mỗi lần tới lá phải sao chép đường đi có độ dài tối đa $h$; tổng số lá tối đa là $\lceil n/2 \rceil$).
- **Độ phức tạp không gian:** $O(h)$ cho ngăn xếp đệ quy và `currentPath` (không tính bộ nhớ lưu trữ danh sách các đường đi đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây cơ bản có 4 nút lá | Cây 8 nút `[1..8]` | `[1->2->4, 1->2->5, 1->3->6->8, 1->3->7]` |
| 2 | Trường hợp biên: cây rỗng và cây 1 nút | Cây rỗng `nullptr`; Cây 1 nút `[42]` | `[]` và `[42]` |
| 3 | Đặc biệt: cây lệch có giá trị âm/trùng | Cây `-3 -> right(5) -> left(-3)` | `[-3->5->-3]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

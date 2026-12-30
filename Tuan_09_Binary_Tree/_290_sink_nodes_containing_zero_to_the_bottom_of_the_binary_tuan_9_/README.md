# Bài 290: Sink nodes containing zero to the bottom of the binary tree (Đẩy các nút chứa giá trị 0 xuống đáy cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_290_sink_nodes_containing_zero_to_the_bottom_of_the_binary_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân chứa các số nguyên (trong đó có một số nút mang giá trị `0`). Hãy đẩy tất cả các nút có giá trị `0` xuống phía dưới (đáy) của cây bằng cách hoán đổi giá trị với các nút con cháu khác `0`, sao cho sau khi biến đổi không có nút mang giá trị `0` nào làm cha (hoặc tổ tiên) của một nút mang giá trị khác `0`.
- **Đầu vào (Input):** Con trỏ nút gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Cây nhị phân sau khi biến đổi thỏa mãn tính chất mọi nút `0` đều nằm bên dưới các nút khác `0` và bảo toàn tập hợp giá trị ban đầu.

## 2. Ý tưởng & Cấu trúc dữ liệu
Sử dụng phép duyệt hậu tự (**Postorder Traversal**: trái $\rightarrow$ phải $\rightarrow$ gốc):
- Trước khi xử lý một nút `root`, ta đảm bảo hai cây con trái và phải của nó đã đẩy toàn bộ giá trị `0` xuống đáy.
- Nếu `root->data == 0`, ta gọi hàm `sink(root)` để đẩy giá trị `0` này đi xuống: nếu con trái khác `0`, hoán đổi với con trái rồi đệ quy `sink(root->left)`; ngược lại nếu con phải khác `0`, hoán đổi với con phải rồi đệ quy `sink(root->right)`. Nếu cả hai con đều là `0` (hoặc rỗng), giá trị `0` đã ở đáy nên dừng lại.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Trong hàm `sinkZeroNodes(root)`, nếu `root == nullptr` thì dừng.
2. **Bước 2:** Gọi đệ quy `sinkZeroNodes(root->left)` và `sinkZeroNodes(root->right)`.
3. **Bước 3:** Nếu `root->data == 0`, gọi hàm `sink(root)`.
4. **Bước 4:** Trong `sink(node)`, ưu tiên kiểm tra `node->left`: nếu `node->left != nullptr && node->left->data != 0` thì hoán đổi `node->data` với `node->left->data` và đệ quy `sink(node->left)`.
5. **Bước 5:** Nếu không, kiểm tra `node->right`: nếu `node->right != nullptr && node->right->data != 0` thì hoán đổi `node->data` với `node->right->data` và đệ quy `sink(node->right)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N^2)$ trong trường hợp xấu nhất (cây lệch dạng danh sách liên kết chứa nhiều số `0` ở trên và số khác `0` ở dưới), trung bình $O(N \log N)$ trên cây cân bằng vì mỗi nút `0` trôi xuống tối đa $H$ bước.
- **Độ phức tạp không gian:** $O(H)$ với $H$ là chiều cao cây cho ngăn xếp đệ quy (xấu nhất $O(N)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi (Inorder) |
| --- | --- | --- | --- |
| 1 | Cây kinh điển có nhiều số `0` ở tầng trên | `[0, 1, 0, null, null, 0, 2, 3, 4]` | `[0, 1, 0, 4, 0, 3, 2]` (mọi `0` ở dưới) |
| 2 | Cây rỗng và cây toàn số `0` | `[]` và `[0, 0, 0]` | `[]` và `[0, 0, 0]` |
| 3 | Cây có số âm và số `0` xếp liên tiếp từ gốc | `[0, 0, 8, -5]` | `[0, 0, -5, 8]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

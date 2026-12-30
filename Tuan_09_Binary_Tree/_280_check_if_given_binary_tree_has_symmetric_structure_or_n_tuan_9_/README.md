# Bài 280: Check if given binary Tree has symmetric structure or not (Kiểm tra cây nhị phân có cấu trúc đối xứng hay không)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_280_check_if_given_binary_tree_has_symmetric_structure_or_n_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy kiểm tra xem cây đó có **cấu trúc đối xứng** qua trục đi qua nút gốc hay không (tức là cấu trúc cây con trái và cây con phải là ảnh phản chiếu gương của nhau, không xét giá trị dữ liệu tại các nút).

- **Input:** Con trỏ nút gốc `root` của cây nhị phân.
- **Output:** Giá trị boolean `true` nếu cây có cấu trúc đối xứng, ngược lại trả về `false`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Một cây nhị phân có cấu trúc đối xứng khi:
- Cây rỗng (`root == nullptr`) luôn đối xứng.
- Ngược lại, cây con trái `root->left` và cây con phải `root->right` phải là ảnh gương về mặt cấu trúc của nhau.

Hai cây con `leftSub` và `rightSub` là ảnh gương về cấu trúc khi và chỉ khi:
1. Cả hai đều rỗng (`nullptr`), hoặc
2. Cả hai đều khác rỗng, đồng thời `leftSub->left` đối xứng gương với `rightSub->right` **và** `leftSub->right` đối xứng gương với `rightSub->left`.

*(Ghi chú: Nếu bài toán yêu cầu đối xứng cả giá trị nút, chỉ cần bổ sung thêm điều kiện `leftSub->data == rightSub->data`.)*

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Trong hàm `hasSymmetricStructure(root)`, nếu `root == nullptr`, trả về `true`.
- **Bước 2:** Gọi hàm đệ quy `isMirrorStructure(root->left, root->right)`.
- **Bước 3:** Trong `isMirrorStructure(leftSub, rightSub)`:
  - Nếu cả `leftSub` và `rightSub` đều bằng `nullptr`, trả về `true`.
  - Nếu chỉ một trong hai bằng `nullptr`, trả về `false`.
- **Bước 4:** Trả về kết quả của phép hội đệ quy `isMirrorStructure(leftSub->left, rightSub->right) && isMirrorStructure(leftSub->right, rightSub->left)`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của cây, vì mỗi cặp nút đối xứng được kiểm tra tối đa 1 lần.
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của cây cho ngăn xếp gọi đệ quy (tốt nhất $O(\log n)$, xấu nhất $O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cấu trúc đối xứng với giá trị khác nhau | Cây `1 -> (2 -> null, 4)` và `(3 -> 5, null)` | `true` |
| 2 | Trường hợp biên: cây rỗng và cây 1 nút | Cây rỗng `nullptr`; Cây 1 nút `[100]` | `true` và `true` |
| 3 | Cấu trúc không đối xứng | Cây `1 -> (2 -> 4, null)` và `(3 -> 5, null)` | `false` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

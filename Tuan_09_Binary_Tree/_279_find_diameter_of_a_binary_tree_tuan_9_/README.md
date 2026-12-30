# Bài 279: Find diameter of a binary tree (Tìm đường kính của cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_279_find_diameter_of_a_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân, hãy tìm **đường kính (diameter)** của cây. Đường kính của cây nhị phân được định nghĩa là số lượng nút trên đường đi dài nhất giữa hai nút bất kỳ trong cây (đường đi này có thể đi qua nút gốc hoặc nằm hoàn toàn trong một cây con).

- **Input:** Con trỏ nút gốc `root` của cây nhị phân.
- **Output:** Một số nguyên là đường kính (tính theo số nút) của cây nhị phân. Nếu cây rỗng, kết quả là `0`.

## 2. Ý tưởng & Cấu trúc dữ liệu
Nếu tính chiều cao riêng lẻ tại mỗi nút rồi tính đường kính, thuật toán sẽ mất $O(n^2)$ thời gian vì phải duyệt lặp lại các cây con.

Để tối ưu xuống $O(n)$, ta sử dụng **duyệt cây theo thứ tự sau (Post-order DFS)** chỉ trong **một lần duyệt duy nhất**:
- Với mỗi nút `root`, hàm đệ quy vừa trả về **chiều cao** của cây con có gốc tại `root`, vừa cập nhật biến tham chiếu `maxDiameter`.
- Đường đi dài nhất đi qua nút `root` sẽ nối sâu nhất từ nhánh trái sang sâu nhất ở nhánh phải, do đó có số nút bằng `leftHeight + rightHeight + 1`.
- Cấu trúc dữ liệu: Cấu trúc `Node` biểu diễn cây nhị phân gồm `data`, `left`, `right`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Khởi tạo `maxDiameter = 0` và gọi hàm đệ quy `heightAndDiameter(root, maxDiameter)`.
- **Bước 2:** Nếu nút hiện tại `root == nullptr`, trả về chiều cao `0`.
- **Bước 3:** Gọi đệ quy tính chiều cao cây con trái `leftHeight` và cây con phải `rightHeight` (đồng thời cập nhật `maxDiameter` bên trong hai cây con này).
- **Bước 4:** Tính đường kính đi qua nút hiện tại: `currentDiameter = leftHeight + rightHeight + 1`. Nếu `currentDiameter > maxDiameter`, cập nhật `maxDiameter = currentDiameter`.
- **Bước 5:** Trả về chiều cao của cây con tại `root` là `max(leftHeight, rightHeight) + 1`. Sau khi duyệt xong, `maxDiameter` chính là kết quả cần tìm.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$ với $n$ là số nút của cây, vì mỗi nút được thăm đúng 1 lần trong quá trình duyệt DFS.
- **Độ phức tạp không gian:** $O(h)$ với $h$ là chiều cao của cây do ngăn xếp gọi đệ quy (trường hợp tốt nhất cây cân bằng là $O(\log n)$, trường hợp xấu nhất cây lệch là $O(n)$).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây cơ bản, đường kính đi qua gốc | Cây 8 nút `[1, 2, 3, 4, 5, 6, 7, 8]` (đường đi dài nhất `4-2-1-3-5-7`) | `6` |
| 2 | Trường hợp biên: cây rỗng và cây 1 nút | Cây rỗng `nullptr`; Cây 1 nút `[-42]` | `0` và `1` |
| 3 | Đặc biệt: đường kính không đi qua gốc | Cây lệch trái có cây con sâu ở cả 2 nhánh của nút `2` (đường đi `8-6-4-2-5-7-9`) | `7` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

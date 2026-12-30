# Bài 195: Print left view of binary tree (In góc nhìn bên trái của cây nhị phân)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_195_print_left_view_of_binary_tree_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. **Góc nhìn bên trái (Left View)** của cây nhị phân là tập hợp các nút có thể nhìn thấy khi nhìn cây từ phía bên trái — tức là **nút đầu tiên (trái nhất) của mỗi tầng** theo thứ tự từ trên xuống dưới.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa giá trị các nút thuộc góc nhìn bên trái từ tầng gốc đến tầng sâu nhất.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **hàng đợi (`std::queue<Node*>`)** để thực hiện duyệt theo chiều rộng (BFS - Level Order Traversal).
- Tại mỗi tầng, ta biết chính xác số nút thuộc tầng đó (`sz = q.size()`).
- Vì các nút trong hàng đợi ở mỗi tầng luôn được duyệt từ trái sang phải, nút đầu tiên được pop ở chỉ số `i == 0` chính là nút ngoài cùng bên trái của tầng đó.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q`, đưa `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy số lượng nút ở tầng hiện tại: `sz = q.size()`.
   - Lặp `i` từ `0` đến `sz - 1`:
     - Lấy nút `curr` ở đầu hàng đợi và xóa khỏi `q`.
     - Nếu `i == 0`, thêm `curr->val` vào mảng kết quả `result`.
     - Nếu `curr->left != nullptr`, đưa `curr->left` vào `q`.
     - Nếu `curr->right != nullptr`, đưa `curr->right` vào `q`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là tổng số nút của cây (mỗi nút đi qua hàng đợi đúng 1 lần).
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi (trong trường hợp tệ nhất bằng số lượng lá tối đa ở một tầng).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây có nhánh phải sâu hơn nhánh trái | `[1, 2, 3, null, 4, 5, 6, null, null, 7]` | `[1, 2, 4, 7]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây 1 nút giá trị âm | `[-5]` | `[-5]` |
| 3 | Cây lệch hoàn toàn về bên phải | `[10, null, 20, null, 30, null, 40]` | `[10, 20, 30, 40]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

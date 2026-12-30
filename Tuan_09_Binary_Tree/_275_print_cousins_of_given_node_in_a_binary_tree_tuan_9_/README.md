# Bài 275: Print cousins of given node in a binary tree (In các anh em họ của một nút cho trước trong cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_275_print_cousins_of_given_node_in_a_binary_tree_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có các giá trị phân biệt và một giá trị mục tiêu `target`. Hãy tìm và in ra tất cả các nút là **anh em họ (cousins)** của nút mang giá trị `target` (tức các nút nằm ở cùng độ sâu với `target` nhưng không có chung nút cha với `target`).
- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân và số nguyên `target`.
- **Đầu ra (Output):** Mảng chứa giá trị tất cả các nút anh em họ của `target` theo thứ tự từ trái sang phải. Nếu không có anh em họ, trả về mảng rỗng.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta sử dụng **duyệt theo tầng (BFS)** bằng hàng đợi `std::queue<TreeNode*>`:
- Khi đang duyệt tầng của nút cha, nếu phát hiện nút `curr` có con trái hoặc con phải bằng `target`, ta đánh dấu `found = true` và **không đưa cả hai con của `curr` vào hàng đợi**.
- Việc bỏ qua cả hai con của `curr` giúp tự động loại trừ chính nút `target` và anh em ruột của nó khỏi tầng tiếp theo.
- Tất cả các nút cha khác cùng tầng với `curr` vẫn đẩy con của chúng vào hàng đợi bình thường. Do đó, khi kết thúc vòng lặp của tầng đó, toàn bộ phần tử còn lại trong hàng đợi chính xác là các anh em họ của `target`.

## 3. Các bước thực hiện giải thuật
- **Bước 1:** Kiểm tra nếu `root == nullptr` hoặc `root->val == target` thì trả về mảng rỗng (nút gốc không có anh em họ).
- **Bước 2:** Khởi tạo hàng đợi `q` chứa `root` và biến cờ `found = false`.
- **Bước 3:** Trong khi `!q.empty()` và `!found`:
  - Lấy số lượng nút `levelSize = q.size()` của tầng hiện tại.
  - Duyệt từng nút `curr` trong tầng:
    - Kiểm tra `curr->left` hoặc `curr->right` có mang giá trị `target` hay không.
    - Nếu có, gán `found = true` và bỏ qua việc đẩy các con của `curr` vào `q`.
    - Nếu không, đẩy `curr->left` và `curr->right` (nếu khác `nullptr`) vào `q`.
- **Bước 4:** Nếu `found == true`, lấy toàn bộ giá trị còn lại trong `q` đưa vào mảng kết quả. Nếu không, trả về mảng rỗng.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(N)$ với $N$ là số nút của cây, vì mỗi nút được đưa vào và lấy ra khỏi hàng đợi tối đa 1 lần.
- **Độ phức tạp không gian:** $O(W) \le O(N)$ cho hàng đợi BFS, với $W$ là độ rộng tối đa (số nút lớn nhất trên một tầng) của cây.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây đầy đủ `[1..7]`, tìm anh em họ của `5` | Cây `[1..7]`, `target = 5` | `[6, 7]` |
| 2 | Cây không đối xứng, có đúng 1 anh em họ | Cây `[1, 2, 3, 4, 5, null, 6]`, `target = 4` | `[6]` |
| 3 | Trường hợp biên: gốc, tầng 1 chỉ có anh em ruột, không tồn tại, cây rỗng | `target = 1`, `2`, `99`, cây rỗng | `[]`, `[]`, `[]`, `[]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

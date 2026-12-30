# Bài 194: Print all nodes of a given binary tree in specific order (In các nút của cây nhị phân theo thứ tự đặc biệt)

- **Tuần:** Tuần 6 — Queue
- **Thư mục:** `_194_print_all_nodes_of_a_given_binary_tree_in_specific_orde_tuan_6_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một cây nhị phân có gốc `root`. Hãy in tất cả các nút theo **thứ tự đặc biệt từng tầng từ trên xuống dưới**:
- Tầng gốc in `root`.
- Với mỗi tầng tiếp theo, ghép cặp đối xứng các nút từ **hai đầu ngoài cùng tiến dần vào chính giữa** (nút trái nhất, nút phải nhất, nút trái thứ hai, nút phải thứ hai, ...).
- Ví dụ với cây nhị phân hoàn hảo 4 tầng `(1..15)`: kết quả là `[1, 2, 3, 4, 7, 5, 6, 8, 15, 9, 14, 10, 13, 11, 12]`.

- **Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.
- **Đầu ra (Output):** Mảng `std::vector<int>` chứa các nút theo thứ tự đặc biệt nêu trên.

## 2. Ý tưởng & Cấu trúc dữ liệu
Ta dùng **hàng đợi (`std::queue<Node*>`)** để duyệt BFS theo từng tầng, thu thập danh sách nút của mỗi tầng vào mảng `level`, rồi dùng kỹ thuật **hai con trỏ (`l = 0`, `r = sz - 1`)** đi từ hai đầu vào giữa:
- Trên cây nhị phân hoàn hảo, cách này cho kết quả hoàn toàn trùng khớp với kỹ thuật dùng 2 hàng đợi song song (`q1` đẩy trái rồi phải, `q2` đẩy phải rồi trái).
- Ưu điểm vượt trội của duyệt theo tầng + hai con trỏ là xử lý an toàn và chính xác cả với **cây nhị phân không hoàn hảo** (tầng có số lượng nút lẻ hoặc bị khuyết nút con) mà không gặp lỗi lệch đồng bộ giữa 2 hàng đợi.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về mảng rỗng.
2. **Bước 2:** Khởi tạo `std::queue<Node*> q` và đẩy `root` vào `q`.
3. **Bước 3:** Trong khi `q` chưa rỗng:
   - Lấy kích thước tầng hiện tại `sz = q.size()`, tạo mảng `level`.
   - Lặp `sz` lần: pop nút `curr`, lưu `curr->val` vào `level`, đồng thời đẩy `curr->left` và `curr->right` (nếu khác `nullptr`) vào `q`.
   - Khởi tạo `l = 0`, `r = sz - 1`.
   - Trong khi `l <= r`:
     - Thêm `level[l]` vào `result`.
     - Nếu `l < r`, thêm tiếp `level[r]` vào `result`.
     - Tăng `l`, giảm `r`.
4. **Bước 4:** Trả về `result`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(n)$, với $n$ là số nút của cây. Mỗi nút được đưa vào hàng đợi 1 lần và ghép cặp 1 lần.
- **Độ phức tạp không gian:** $O(n)$ cho hàng đợi và mảng `level` (tối đa bằng độ rộng lớn nhất của cây).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân hoàn hảo 4 tầng (1..15) | `[1..15]` | `[1, 2, 3, 4, 7, 5, 6, 8, 15, 9, 14, 10, 13, 11, 12]` |
| 2a | Cây rỗng | `[]` | `[]` |
| 2b | Cây chỉ có 1 nút | `[7]` | `[7]` |
| 3 | Cây không hoàn hảo có số âm và tầng lẻ nút | `[-1, 2, 3, 4, 5, null, 6]` | `[-1, 2, 3, 4, 6, 5]` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

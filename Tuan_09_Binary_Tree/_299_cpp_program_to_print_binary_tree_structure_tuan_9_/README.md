# Bài 299: C++ Program to Print Binary Tree Structure (Chương trình C++ in cấu trúc cây nhị phân)

- **Tuần:** Tuần 9 — Binary Tree
- **Thư mục:** `_299_cpp_program_to_print_binary_tree_structure_tuan_9_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Viết chương trình C++ hiển thị trực quan cấu trúc của một cây nhị phân dưới dạng sơ đồ ASCII trên console, giúp phân biệt rõ nút gốc, nhánh con phải, nhánh con trái và độ sâu phân cấp của từng nút.

**Đầu vào (Input):** Con trỏ gốc `root` của cây nhị phân.  
**Đầu ra (Output):** Chuỗi ASCII thể hiện cấu trúc cây xoay ngang (nhánh phải ở phía trên, nút gốc ở giữa, nhánh trái ở phía dưới).

## 2. Ý tưởng & Cấu trúc dữ liệu
- **Cấu trúc dữ liệu:** Cấu trúc liên kết ngược `Trunk` (lưu `prev` trỏ về tiền tố của mức cha và chuỗi `str` cho cột hiện tại). Vì `Trunk` được khai báo như biến cục bộ trên stack trong lời gọi đệ quy, ta không cần cấp phát/giải phóng động cho các nhánh vẽ.
- **Ý tưởng giải thuật (Duyệt Right → Root → Left):**
  - Duyệt cây con phải trước để in phần trên, sau đó in nút hiện tại, cuối cùng duyệt cây con trái để in phần dưới.
  - Dùng ký hiệu `.---` cho con phải, `` `--- `` cho con trái, `---` cho nút gốc và `|` để nối đường dọc giữa nhánh trên và nhánh dưới của cùng một nút cha.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Nếu `root == nullptr`, trả về `"(empty tree)\n"`.
2. **Bước 2:** Trong hàm đệ quy `printTreeHelper(root, prev, isRight, oss)`:
   - Khởi tạo biến `trunk(prev, "    ")` cho mức hiện tại.
   - Gọi đệ quy xuống cây con phải `root->right` với `isRight = true`.
3. **Bước 3:** Cập nhật nhãn cho `trunk` tại nút hiện tại:
   - Nếu `prev == nullptr`: `trunk.str = "---"`.
   - Nếu `isRight == true`: `trunk.str = ".---"` và đánh dấu `prevStr = "   |"`.
   - Ngược lại (`isRight == false`): `trunk.str = "`---"` và xóa thanh dọc ở `prev->str` vì nhánh trái là nhánh cuối cùng.
4. **Bước 4:** Gọi `showTrunks(&trunk, oss)` in chuỗi tiền tố từ gốc xuống, sau đó in giá trị `root->val`.
5. **Bước 5:** Cập nhật `prev->str = prevStr` (nếu `prev != nullptr`), đặt `trunk.str = "   |"`, rồi gọi đệ quy xuống cây con trái `root->left` với `isRight = false`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $\mathcal{O}(n \cdot h)$ trong trường hợp xấu nhất (hoặc $\mathcal{O}(n^2)$ với cây lệch), vì tại mỗi nút trong $n$ nút, hàm `showTrunks` đi ngược tối đa $h$ cấp cha để in tiền tố của dòng đó.
- **Độ phức tạp không gian:** $\mathcal{O}(h)$ cho ngăn xếp đệ quy và chuỗi `Trunk` trên stack (chưa tính chuỗi kết quả đầu ra).

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Cây nhị phân 6 nút | `[1, 2, 3, 4, null, 5, 6]` | Cây ASCII xoay ngang với `.--- 6`, `.--- 3`, `` `--- 5 ``, `--- 1`, `` `--- 2 ``, `` `--- 4 `` |
| 2 | Cây rỗng và cây 1 nút | `nullptr` và `[7]` | `"(empty tree)\n"` và `"--- 7\n"` |
| 3 | Cây có giá trị âm, trùng lặp | `[-1, -2, -2, null, -3]` | Cây ASCII hiển thị đúng đường nối `   \|    .--- -3` giữa `-1` và `-2` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

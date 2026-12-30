# Bài 337: Lexicographic sorting of given set of keys (Sắp xếp từ điển cho tập khóa bằng Trie)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_337_lexicographic_sorting_of_given_set_of_keys_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một tập hợp gồm $N$ chuỗi (khóa). Hãy sắp xếp toàn bộ các chuỗi đó theo thứ tự từ điển tăng dần (lexicographical order) bằng cách sử dụng cấu trúc dữ liệu Trie (bao gồm cả trường hợp có chuỗi trùng lặp hoặc chuỗi là tiền tố của chuỗi khác).

- **Đầu vào:** Mảng chuỗi `keys`.
- **Đầu ra:** Mảng các chuỗi đã sắp xếp theo thứ tự từ điển tăng dần.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Khi chèn các chuỗi vào **Trie**, mỗi nút lưu danh sách các ký tự con theo thứ tự tăng dần (sử dụng `std::map<char, TrieNode*>`).
- Tại mỗi nút, lưu bộ đếm `wordCount` để ghi nhận số lần một chuỗi kết thúc tại nút đó (hỗ trợ giữ lại đúng số lượng phần tử trùng lặp).
- Khi thực hiện duyệt tiền thứ tự (**Preorder DFS**) từ nút gốc theo các cạnh con tăng dần, các chuỗi ngắn hơn (tiền tố) sẽ được xuất trước các chuỗi dài hơn, và các nhánh ký tự nhỏ hơn luôn được duyệt trước — tạo ra đúng thứ tự từ điển chuẩn.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Khởi tạo Trie với nút gốc rỗng.
2. **Bước 2:** Chèn lần lượt từng chuỗi trong `keys` vào Trie; tại nút kết thúc chuỗi, tăng `wordCount` thêm `1`.
3. **Bước 3:** Gọi hàm duyệt `preorder(node, current, out)`:
   - Nếu `node->wordCount > 0`, thêm `current` vào mảng kết quả `out` đúng `wordCount` lần.
   - Duyệt từng cặp `(ch, child)` trong `node->children` (đã sắp theo `ch` tăng dần): đẩy `ch` vào cuối `current`, đệ quy xuống `child`, rồi bỏ `ch` ra (backtrack).
4. **Bước 4:** Trả về mảng kết quả `out`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(S \log \Sigma)$, trong đó $S$ là tổng độ dài của tất cả các chuỗi và $\Sigma$ là kích thước bảng chữ cái (với bảng chữ cái ASCII cố định, $\log \Sigma$ là hằng số nên tiệm cận $O(S)$).
- **Độ phức tạp không gian:** $O(S)$ để lưu trữ cây Trie và danh sách kết quả.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Tập 14 từ có lặp lại | `{"lexicographic", "sorting", "of", "a", ...}` | `{"a", "a", "accomplished", "be", "can", ...}` |
| 2 | Nhiều tiền tố lồng nhau | `{"apple", "app", "apricot", "a", "apply", "app"}` | `{"a", "app", "app", "apple", "apply", "apricot"}` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, chuỗi `""`) | `{}`, `{"only"}`, `{"b", "", "a", ""}` | `{}` / `{"only"}` / `{"", "", "a", "b"}` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~

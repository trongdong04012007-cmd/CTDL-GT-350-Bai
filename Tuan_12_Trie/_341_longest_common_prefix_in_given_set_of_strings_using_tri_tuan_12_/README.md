# Bài 341: Longest Common Prefix in given set of strings (using Trie) (Tìm tiền tố chung dài nhất bằng Trie)

- **Tuần:** Tuần 12 — Trie
- **Thư mục:** `_341_longest_common_prefix_in_given_set_of_strings_using_tri_tuan_12_`
- **Ngôn ngữ:** C++ (chuẩn C++11)

## 1. Mô tả bài toán
Cho một mảng gồm $N$ chuỗi ký tự `strs`. Hãy tìm **tiền tố chung dài nhất (Longest Common Prefix - LCP)** xuất hiện ở đầu tất cả các chuỗi trong mảng bằng cách sử dụng cấu trúc dữ liệu Trie. Nếu không có tiền tố chung nào, trả về chuỗi rỗng `""`.

- **Đầu vào:** Mảng chuỗi `strs`.
- **Đầu ra:** Chuỗi tiền tố chung dài nhất.

## 2. Ý tưởng & Cấu trúc dữ liệu
- Khi chèn toàn bộ các chuỗi vào cây **Trie**, phần tiền tố chung của tất cả các chuỗi chính là đoạn đường đi **không bị phân nhánh** bắt đầu từ nút gốc `root`.
- Cụ thể, ta chỉ có thể đi tiếp xuống nếu nút hiện tại có đúng **1 nút con** (`children.size() == 1`) và **không có chuỗi nào kết thúc tại đây** (`!isEnd`). Ngay khi nút hiện tại rẽ nhánh (`children.size() > 1`), hết nhánh (`children.size() == 0`) hoặc có một chuỗi ngắn kết thúc (`isEnd == true`), đường đi chung chấm dứt.

## 3. Các bước thực hiện giải thuật
1. **Bước 1:** Kiểm tra nếu mảng `strs` rỗng thì trả về `""`.
2. **Bước 2:** Duyệt từng chuỗi trong `strs`:
   - Nếu gặp chuỗi rỗng `""`, tiền tố chung chắc chắn là `""` nên trả về ngay.
   - Chèn chuỗi đó vào Trie.
3. **Bước 3:** Khởi tạo chuỗi kết quả `lcp = ""` và con trỏ `curr = root`.
4. **Bước 4:** Lặp chừng nào `!curr->isEnd && curr->children.size() == 1`:
   - Lấy ký tự duy nhất từ `curr->children.begin()`, nối vào `lcp`.
   - Di chuyển `curr` tới nút con đó.
5. **Bước 5:** Trả về `lcp`.

## 4. Phân tích độ phức tạp
- **Độ phức tạp thời gian:** $O(S)$, trong đó $S$ là tổng độ dài tất cả các chuỗi (để chèn vào Trie) cộng thêm $O(L_{\min})$ cho bước đi xuống tìm LCP.
- **Độ phức tạp không gian:** $O(S)$ để lưu cây Trie.

## 5. Test Cases (Input & Output)
| STT | Mô tả | Input | Output mong đợi |
| --- | --- | --- | --- |
| 1 | Có tiền tố chung rõ ràng | `{"codable", "code", "coder", "coding"}` | `"cod"` |
| 2 | Không có LCP & một từ là tiền tố | `2a: {"dog", "racecar", "car"}`; `2b: {"flower", "flow", "flowerbed"}` | `""` / `"flow"` |
| 3 | Trường hợp biên (rỗng, 1 phần tử, giống hệt) | `{}`, `{"abc", "", "ab"}`, `{"alone"}`, `{"trie", "trie", "trie"}` | `""` / `""` / `"alone"` / `"trie"` |

## 6. Hướng dẫn biên dịch và chạy
~~~bash
g++ -std=c++11 -O2 -Wall main.cpp -o main
./main
~~~
